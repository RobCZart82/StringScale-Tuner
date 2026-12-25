#include "pitch_detector.hpp"
#include "pitch_prefilter.hpp"
#include "tuning.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

namespace {
constexpr double pi = 3.14159265358979323846;

std::vector<float> signal(double hz, int sampleRate, bool harmonic = false) {
    const std::size_t n = 4096;
    std::vector<float> samples(n);
    for (std::size_t i = 0; i < n; ++i) {
        const double t = static_cast<double>(i) / sampleRate;
        double s = 0.5 * std::sin(2 * pi * hz * t);
        if (harmonic)
            s += 0.65 * std::sin(2 * pi * hz * 2 * t)
               + 0.24 * std::sin(2 * pi * hz * 3 * t);
        samples[i] = static_cast<float>(s);
    }
    return samples;
}

void expect(bool ok, const char* msg) {
    if (!ok) {
        std::cerr << "FAIL: " << msg << '\n';
        std::exit(1);
    }
}

std::vector<float> weakFundamental(double hz, double fundamental, double phase,
                                   bool decaying) {
    std::vector<float> samples(4096);
    std::mt19937 rng(42);
    std::uniform_real_distribution<double> noise(-0.001, 0.001);
    for (std::size_t i = 0; i < samples.size(); ++i) {
        const double angle = 2 * pi * hz * i / 12000.0 + phase;
        const double envelope = decaying ? std::exp(-static_cast<double>(i) / samples.size()) : 1.0;
        samples[i] = static_cast<float>(envelope * (fundamental * std::sin(angle)
            + 0.65 * std::sin(2 * angle) + 0.02 * std::sin(3 * angle)) + noise(rng));
    }
    return samples;
}

std::vector<float> filteredOddHarmonics(double hz, double phase) {
    std::vector<float> samples;
    double lowpass = 0.0;
    constexpr double alpha = 2 * pi * 1200 / 48000;
    for (int i = 0; i < 18000; ++i) {
        const double angle = 2 * pi * hz * i / 48000 + phase;
        double sample = 0.0;
        for (int harmonic = 1; harmonic <= 11; harmonic += 2)
            sample += 0.2 * std::sin(harmonic * angle) / harmonic;
        lowpass += alpha * (static_cast<float>(sample) - lowpass);
        if (i % 4 == 3) samples.push_back(static_cast<float>(lowpass));
    }
    return {samples.end() - 4096, samples.end()};
}
}

int main() {
    strings::PitchDetector detector;
    const auto knownTone = signal(110.0, 12000);
    expect(detector.estimate(knownTone, 12000, 25.0, 5999.0).valid,
           "An upper bound below Nyquist must be accepted");
    for (double maxHz : {6000.0, 6001.0}) {
        expect(!detector.estimate(knownTone, 12000, 25.0, maxHz).valid,
               "An upper bound at or above Nyquist must be rejected");
    }
    for (double endpoint : {25.0, 700.0}) {
        const auto estimate = detector.estimate(signal(endpoint, 12000), 12000, 25, 700);
        expect(estimate.valid && std::abs(strings::centsBetween(estimate.hz, endpoint)) < 0.01,
               "Inclusive endpoint tone must be recognized");
    }
    double previousHz = 0.0;
    for (int tenth = 6900; tenth < 7000; ++tenth) {
        const double hz = tenth / 10.0;
        const auto tone = detector.estimate(signal(hz, 12000), 12000);
        expect(tone.valid && tone.hz > previousHz && tone.hz < 700.0,
               "Rising tones below the ceiling must stay distinct and increasing");
        expect(std::abs(strings::centsBetween(tone.hz, hz)) < 1.0,
               "Upper-range interpolation error must stay below one cent");
        previousHz = tone.hz;
    }
    const auto nearCeiling = detector.estimate(signal(699.0, 12000), 12000, 25, 700);
    expect(nearCeiling.valid && nearCeiling.hz < 700.0 &&
           std::abs(strings::centsBetween(nearCeiling.hz, 699.0)) < 1.0,
           "A tone just below the ceiling must retain its distinct frequency");
    for (double outside : {24.8, 710.0}) {
        const auto estimate = detector.estimate(signal(outside, 12000), 12000, 25, 700);
        expect(!estimate.valid, "Tone beyond endpoint tolerance must be rejected");
    }

    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double infinity = std::numeric_limits<double>::infinity();
    for (double hz : {828.0, 840.0, 880.0, 889.0, 1000.0, 1320.0}) {
        expect(!detector.estimate(signal(hz, 12000), 12000, 25.0, 700.0).valid,
               "Out-of-band tone must not be reported at a lower octave");
    }

    for (double hz : {880.0, 1000.0}) {
        std::mt19937 rng(42);
        std::uniform_real_distribution<float> noise(-0.12f, 0.12f);
        std::vector<float> samples(4096);
        for (std::size_t i = 0; i < samples.size(); ++i)
            samples[i] = 0.5f * std::sin(2 * pi * hz * i / 12000.0) + noise(rng);
        expect(!detector.estimate(samples, 12000, 25.0, 700.0).valid,
               "Noise must not make an out-of-band tone appear at a lower octave");
    }

    for (double hz : {440.0, 500.0, 660.0}) {
        auto samples = signal(2 * hz, 12000);
        for (std::size_t i = 0; i < samples.size(); ++i)
            samples[i] += 0.02f * std::sin(2 * pi * hz * i / 12000.0);
        const auto estimate = detector.estimate(samples, 12000, 25.0, 700.0);
        expect(estimate.valid && std::abs(strings::centsBetween(estimate.hz, hz)) < 5.0,
               "A strong out-of-band harmonic must not hide a measurable fundamental");
    }

    // Match the capture prefilter and decimation cadence. Discard its
    // startup transient before checking a full rolling window.
    const auto filteredTone = [](double hz, double fundamental, double phase = 0.0,
                                 int inputRate = 48000, double amplitude = 0.5) {
        PitchPrefilter filter;
        std::vector<float> samples;
        samples.reserve(4096);
        int cadence = 0;
        double previous = 0.0;
        for (int i = 0; samples.size() < 4096; ++i) {
            const double angle = 2 * pi * hz * i / inputRate + phase;
            const double sample = amplitude * (fundamental * std::sin(angle) +
                                         std::sin((fundamental > 0 ? 2 : 1) * angle));
            const double filtered = filter.process(sample, inputRate);
            cadence += 12000;
            if (cadence >= inputRate) {
                cadence -= inputRate;
                if (i >= inputRate / 24)
                    samples.push_back(static_cast<float>(filtered + (previous - filtered) * cadence / 12000.0));
            }
            previous = filtered;
        }
        return samples;
    };
    for (int hz = 704; hz <= 2200; hz += 2) {
        if (detector.estimate(filteredTone(hz, 0), 12000).valid) {
            std::cerr << "Out-of-band sweep frequency: " << hz << " Hz\n";
            expect(false, "Filtered high tone produced a false pitch");
        }
    }
    for (int hz = 2202; hz <= 4000; hz += 2) {
        expect(!detector.estimate(filteredTone(hz, 0, 0.7, 48000, 0.95), 12000).valid,
               "A near-full-scale high tone must not create a false pitch");
    }
    for (int inputRate : {22050, 44100, 96000}) {
        for (double hz : {1299.0, 1558.0, 1670.0, 2636.0, 2638.0, 2640.0, 2642.0, 3370.0, 3500.0, 4000.0}) {
            expect(!detector.estimate(filteredTone(hz, 0, 0.7, inputRate, 0.95), 12000).valid,
                   "Alternate capture rates must suppress high false pitches");
        }
    }
    for (double hz : {3500.0, 3503.0, 3510.0, 3520.0}) {
        expect(!detector.estimate(filteredTone(hz, 0, 0.7), 12000).valid,
               "Spectral leakage must not create an in-band octave");
    }
    for (int hz = 352; hz <= 696; hz += 2) {
        const auto result = detector.estimate(filteredTone(hz, 0.04), 12000);
        if (!result.valid || std::abs(strings::centsBetween(result.hz, hz)) >= 5.0) {
            std::cerr << "Weak fundamental sweep frequency: " << hz << " Hz\n";
            expect(false, "A dominant out-of-band harmonic hid the fundamental");
        }
    }

    for (double invalid : {nan, infinity, -infinity, 0.0, -1.0}) {
        expect(!detector.estimate(knownTone, 12000, invalid, 700.0).valid,
               "Invalid minimum frequency must be rejected");
        expect(!detector.estimate(knownTone, 12000, 25.0, invalid).valid,
               "Invalid maximum frequency must be rejected");
    }
    expect(!detector.estimate(knownTone, 12000, 1e-300, 2e-300).valid,
           "Unrepresentable minimum lag must be rejected before integer conversion");
    const auto wideRange = detector.estimate(knownTone, 12000, 1e-300, 700.0);
    expect(wideRange.valid && std::abs(strings::centsBetween(wideRange.hz, 110.0)) < 5.0,
           "Tiny lower bound must be safely limited to the available input window");
    expect(!detector.estimate(knownTone, 0).valid &&
           !detector.estimate(knownTone, -1).valid &&
           !detector.estimate(knownTone, 12000, 700.0, 25.0).valid,
           "Invalid sample rate or reversed frequency range must be rejected");
    for (float invalid : {std::numeric_limits<float>::quiet_NaN(),
                          std::numeric_limits<float>::infinity(),
                          -std::numeric_limits<float>::infinity()}) {
        for (std::size_t index : {std::size_t(0), knownTone.size()/2, knownTone.size()-1}) {
            auto samples = knownTone;
            samples[index] = invalid;
            expect(!detector.estimate(samples, 12000).valid,
                   "Nonfinite PCM must be rejected");
        }
    }
    for (const double hz : {30.867706, 41.203445, 73.416192, 82.406889,
                            110.0, 146.832384, 164.813778, 196.0, 246.941651, 329.627557}) {
        for (const bool harmonics : {false, true}) {
            const auto result = detector.estimate(signal(hz, 12000, harmonics),
                                                  12000, 25.0, 700.0);
            const double cents = strings::centsBetween(result.hz, hz);
            std::cout << hz << " Hz; harmonics=" << harmonics
                      << "; estimate=" << result.hz
                      << "; confidence=" << result.confidence
                      << "; error(cents)=" << cents << '\n';
            expect(result.valid && std::abs(cents) < 5.0,
                   "Known guitar/bass test tone pitch error >= 5 cents");
        }
    }

    // Review regression: sample-grid error in a rich but genuine single-period
    // tone must not trigger octave lowering after the capture prefilter.
    for (double hz : {82.406889, 329.627557, 600.0, 645.0, 648.0, 648.5, 649.0, 652.0, 680.0}) {
        for (double phase : {0.0, 0.7}) {
            const auto result = detector.estimate(filteredOddHarmonics(hz, phase),
                                                   12000, 25.0, 700.0);
            if (!result.valid || std::abs(strings::centsBetween(result.hz, hz)) >= 5.0) {
                std::cerr << "Odd harmonics: " << hz << " Hz, detected=" << result.hz << '\n';
                expect(false, "Harmonic-rich single-period tone was incorrectly lowered");
            }
        }
    }

    // Include the audit's E2->E3 regression and every preset reference, with
    // detuning, independent phases, noise and a plucked-style decay. A real
    // upper-octave tone must stay in that octave when its fundamental is absent.
    int octaveCases = 0;
    for (const auto& preset : strings::presets()) {
        for (const auto& target : preset.targets) {
            for (double detuning : {-40.0, 0.0, 40.0}) {
                const double hz = target.hz * std::pow(2.0, detuning / 1200.0);
                for (double fundamental : {0.05, 0.1}) {
                    for (bool decaying : {false, true}) {
                        const auto result = detector.estimate(
                            weakFundamental(hz, fundamental, 0.7, decaying), 12000, 25.0, 700.0);
                        if (!result.valid || std::abs(strings::centsBetween(result.hz, hz)) >= 5.0) {
                            std::cerr << "Weak fundamental: " << hz << " Hz, amplitude=" << fundamental
                                      << ", decay=" << decaying << ", detected=" << result.hz << '\n';
                            expect(false, "Dominant second harmonic caused an octave/pitch error");
                        }
                        ++octaveCases;
                    }
                }
                for (bool harmonics : {false, true}) {
                    const auto upper = detector.estimate(signal(2 * hz, 12000, harmonics),
                                                         12000, 25.0, 700.0);
                    expect(upper.valid && std::abs(strings::centsBetween(upper.hz, 2 * hz)) < 5.0,
                           "A real upper-octave tone was incorrectly lowered");
                    ++octaveCases;
                }
            }
        }
    }
    std::cout << octaveCases << " octave regression cases passed.\n";

    expect(!detector.estimate(std::vector<float>(4096, 0.0f), 12000).valid,
           "Silence must not generate a pitch");
    std::mt19937 rng(12345);
    std::uniform_real_distribution<float> noise(-0.5f, 0.5f);
    std::vector<float> randomNoise(4096);
    for (float& s : randomNoise) s = noise(rng);
    expect(!detector.estimate(randomNoise, 12000).valid,
           "Broadband noise must not generate a confident pitch");

    expect(strings::measuredNote(82.406889) == "E2", "Measured low E must include octave 2");
    expect(strings::measuredNote(164.813778) == "E3", "Measured E3 must not be relabeled as target D3");
    expect(strings::measuredNote(329.627557) == "E4", "Measured high E must include octave 4");
    expect(strings::measuredNote(0) == "—", "Silence has no note name");
    expect(strings::measuredNote(110.0 * 442.0 / 440.0, 442.0) == "A2", "Note naming must respect calibration");
    const auto& guitar = strings::presets().front();
    expect(strings::closestString(guitar, 110.0)->number == 5,
           "110 Hz must match 5th guitar string");
    expect(strings::closestString(guitar, 82.41)->number == 6,
           "82.4 Hz must match 6th guitar string");
    const auto& bass = strings::presets().back();
    expect(strings::closestString(bass, 30.867706)->number == 5,
           "B0 must match 5th bass string");
    std::cout << "All tests passed.\n";
    return 0;
}


