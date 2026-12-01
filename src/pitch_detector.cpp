#include "pitch_detector.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace strings {

PitchEstimate PitchDetector::estimate(const std::vector<float>& data,
                                       int sampleRate,
                                       double minHz,
                                       double maxHz) const {
    PitchEstimate result;
    if (sampleRate <= 0 || !std::isfinite(minHz) || !std::isfinite(maxHz) ||
        minHz <= 0 || minHz >= maxHz || maxHz >= sampleRate / 2.0 || data.size() < 512 ||
        data.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        return result;

    // Clamp in floating point before converting to int. Tiny positive bounds
    // can otherwise overflow the conversion, even with an ordinary 4096-frame input.
    const double boundaryRatio = std::exp2(5.0 / 1200.0);
    // Search past both limits so a minimum beyond the allowed interval is
    // measured and rejected, rather than mistaken for a minimum at the edge.
    const double maximumLag = std::min(std::ceil(sampleRate / minHz * boundaryRatio) + 1,
                                       static_cast<double>(data.size() / 2));
    const double minimumLag = std::max(2.0, std::floor(sampleRate / maxHz / boundaryRatio) - 1);
    if (!std::isfinite(minimumLag) || maximumLag <= minimumLag + 2) return result;
    const int maxLag = static_cast<int>(maximumLag);
    const int minLag = static_cast<int>(minimumLag);

    // Remove DC and reject digital silence. A clean signal gate is also applied
    // by AudioCapture, so this is a second defensive check for direct callers.
    double mean = 0.0;
    for (float s : data) {
        if (!std::isfinite(s)) return result;
        mean += s;
    }
    mean /= static_cast<double>(data.size());

    double energy = 0.0;
    std::vector<double> x(data.size());
    for (std::size_t i = 0; i < data.size(); ++i) {
        x[i] = static_cast<double>(data[i]) - mean;
        energy += x[i] * x[i];
    }
    if (energy / data.size() < 1e-9) return result;

    // Identical comparison length at every lag avoids end-of-buffer bias.
    const int count = static_cast<int>(data.size()) - maxLag;
    std::vector<double> difference(maxLag + 1, 0.0);
    for (int lag = 1; lag <= maxLag; ++lag) {
        double sum = 0.0;
        for (int i = 0; i < count; ++i) {
            const double d = x[i] - x[i + lag];
            sum += d * d;
        }
        difference[lag] = sum;
    }

    std::vector<double> cmnd(maxLag + 1, 1.0);
    double cumulative = 0.0;
    for (int lag = 1; lag <= maxLag; ++lag) {
        cumulative += difference[lag];
        cmnd[lag] = cumulative > 1e-15
            ? difference[lag] * lag / cumulative : 1.0;
    }

    // Choose the first good local minimum rather than the globally lowest
    // harmonic/subharmonic valley, which reduces octave errors.
    constexpr double threshold = 0.16;
    int bestLag = -1;
    for (int lag = minLag; lag < maxLag; ++lag) {
        if (cmnd[lag] >= threshold) continue;
        while (lag + 1 <= maxLag && cmnd[lag + 1] < cmnd[lag]) ++lag;
        bestLag = lag;
        break;
    }
    // Relaxed fallback for mildly distorted/plucked sounds, but reject noise.
    if (bestLag < 0) {
        const auto begin = cmnd.begin() + minLag;
        const auto end = cmnd.begin() + maxLag + 1;
        const auto it = std::min_element(begin, end);
        if (it == end || *it > 0.27) return result;
        bestLag = static_cast<int>(std::distance(cmnd.begin(), it));
    }

    // A dominant second harmonic can create an early, convincing minimum at
    // half the fundamental period. Prefer a nearby doubled period only when
    // its mismatch is substantially smaller. The absolute improvement floor
    // prevents tiny interpolation/noise differences from halving a clean tone.
    const auto refinedLag = [&](int index) {
        double lag = static_cast<double>(index);
        if (index <= 1 || index >= maxLag) return lag;
        const double curvature = cmnd[index - 1] - 2.0 * cmnd[index] + cmnd[index + 1];
        if (std::abs(curvature) > 1e-12)
            lag += std::clamp(0.5 * (cmnd[index - 1] - cmnd[index + 1]) / curvature, -1.0, 1.0);
        return lag;
    };
    const auto minimumMismatch = [&](int index) {
        if (index <= 1 || index >= maxLag) return cmnd[index];
        const double left = cmnd[index - 1];
        const double middle = cmnd[index];
        const double right = cmnd[index + 1];
        const double curvature = left - 2.0 * middle + right;
        if (curvature <= 1e-12) return middle;
        const double offset = refinedLag(index) - index;
        return std::max(0.0, middle + 0.5 * (right - left) * offset
                                      + 0.5 * curvature * offset * offset);
    };
    const auto hasFundamental = [&](double hz, double upperHz, bool requireWindowEnergy = false) {
        double lowerReal = 0.0, lowerImaginary = 0.0;
        double upperReal = 0.0, upperImaginary = 0.0;
        double windowedEnergy = 0.0;
        constexpr double pi = 3.14159265358979323846;
        for (std::size_t i = 0; i < x.size(); ++i) {
            const double angle = 2.0 * pi * hz * i / sampleRate;
            const double upperAngle = 2.0 * pi * upperHz * i / sampleRate;
            const double window = 0.5 - 0.5 * std::cos(2.0 * pi * i / (x.size() - 1));
            const double sample = window * x[i];
            windowedEnergy += sample * sample;
            lowerReal += sample * std::cos(angle);
            lowerImaginary += sample * std::sin(angle);
            upperReal += sample * std::cos(upperAngle);
            upperImaginary += sample * std::sin(upperAngle);
        }
        const double lowerPower = lowerReal * lowerReal + lowerImaginary * lowerImaginary;
        const double upperPower = upperReal * upperReal + upperImaginary * upperImaginary;
        // Require a measurable component at the proposed fundamental, at least
        // 3% of the competing harmonic's amplitude. Hann tapering limits leakage
        // from the strong upper tone into a nonexistent lower component.
        // The relaxed ceiling crossing also needs evidence relative to the
        // whole window: both projections can be tiny for an unrelated tone.
        const double energyFloor = requireWindowEnergy ? 0.0002 * x.size() * windowedEnergy : 0.0;
        return lowerPower > std::max(upperPower * 0.03 * 0.03, energyFloor);
    };
    while (2 * bestLag - 2 <= maxLag) {
        const int first = std::max(bestLag + 1, 2 * bestLag - 2);
        const int last = std::min(maxLag, 2 * bestLag + 2);
        const auto candidate = std::min_element(cmnd.begin() + first,
                                                cmnd.begin() + last + 1);
        const int candidateLag = static_cast<int>(std::distance(cmnd.begin(), candidate));
        // Compare interpolated minima: rounding a short period to a whole
        // sample must not make its doubled period appear intrinsically better.
        const double currentMismatch = minimumMismatch(bestLag);
        const double candidateMismatch = minimumMismatch(candidateLag);
        const double candidateHz = sampleRate / refinedLag(candidateLag);
        // If the short candidate is out of band, verify the in-band octave
        // spectrally even when the period scores are close.
        const bool crossesCeiling = sampleRate / refinedLag(bestLag) > maxHz * boundaryRatio &&
                                    candidateHz <= maxHz * boundaryRatio;
        const bool improvedMismatch = currentMismatch - candidateMismatch >= 0.005 &&
                                      candidateMismatch <= currentMismatch * 0.5;
        if (!crossesCeiling && !improvedMismatch) break;
        if (cmnd[candidateLag] > 0.27) break;
        // Rich harmonic spectra can defeat parabolic mismatch interpolation.
        // A better doubled-period score alone is insufficient evidence.
        if (!hasFundamental(candidateHz, 2 * candidateHz, !improvedMismatch)) break;
        bestLag = candidateLag;
    }

    const double period = refinedLag(bestLag);
    double hz = sampleRate / period;
    const double shortestAllowedPeriod = sampleRate / (maxHz * boundaryRatio);
    // If the first near-exact repeat lies above the frequency ceiling,
    // a longer multiple of that period is not a separate in-band tone.
    // Short periods have fewer samples per cycle, so interpolation error
    // can be larger than at a longer multiple even for a pure tone.
    const int lastShortLag = std::min(bestLag - 1, static_cast<int>(std::ceil(shortestAllowedPeriod)));
    for (int lag = 2; lag <= lastShortLag; ++lag) {
        if (cmnd[lag] > cmnd[lag - 1] || cmnd[lag] > cmnd[lag + 1] ||
            minimumMismatch(lag) > threshold) continue;
        const double shorterPeriod = refinedLag(lag);
        const double multiple = std::round(period / shorterPeriod);
        // The longer period gives a steadier frequency for the projection.
        const double harmonicHz = multiple * hz;
        if (shorterPeriod < shortestAllowedPeriod && multiple >= 2 &&
            std::abs(period - multiple * shorterPeriod) < 0.5 * multiple &&
            harmonicHz < sampleRate / 2.0 && !hasFundamental(hz, harmonicHz))
            return result;
    }

    // CMND normalization skews the quadratic minimum near the upper edge.
    // Refit the unnormalized difference valley before applying the clamp.
    if (hz >= maxHz / boundaryRatio && hz <= maxHz * boundaryRatio &&
        bestLag > 1 && bestLag < maxLag) {
        const double left = difference[bestLag - 1];
        const double middle = difference[bestLag];
        const double right = difference[bestLag + 1];
        const double curvature = left - 2.0 * middle + right;
        if (curvature > 0) {
            const double offset = std::clamp(0.5 * (left - right) / curvature, -1.0, 1.0);
            hz = sampleRate / (bestLag + offset);
            // Stabilize exact endpoint tones against the residual fit bias.
            if (std::abs(std::log2(hz / maxHz)) < 0.5 / 1200.0) hz = maxHz;
        }
    }

    // Interpolation can place an endpoint tone just outside the requested
    // interval (about 3 cents at 700 Hz / 12 kHz). Allow a 5-cent fringe
    // and snap only those endpoint estimates back into the stated interval.
    if (!std::isfinite(hz) || hz < minHz / boundaryRatio ||
        hz > maxHz * boundaryRatio) return result;
    result.hz = std::clamp(hz, minHz, maxHz);
    result.confidence = std::clamp(1.0 - cmnd[bestLag], 0.0, 1.0);
    result.valid = result.confidence >= 0.73;
    return result;
}

} // namespace strings


