#include "audio_capture.hpp"
#include "input_frame.hpp"

#include <QIODevice>

#include <algorithm>
#include <cmath>
#include <limits>

namespace {
bool recentSamplesSupportPitch(const std::vector<float>& frame, int sampleRate, double hz) {
    const double period = sampleRate / hz;
    const auto lag = static_cast<std::size_t>(period);
    const auto count = std::max<std::size_t>(sampleRate / 50, 2 * (lag + 1));
    if (frame.size() < count + lag + 1) return false;

    double recentSum = 0.0, delayedSum = 0.0;
    double recentSquares = 0.0, delayedSquares = 0.0, products = 0.0;
    // Confirm the candidate using the newest 20 ms or two periods, whichever
    // is longer. The full window can still contain a much louder old note.
    for (std::size_t i = frame.size() - count; i < frame.size(); ++i) {
        const double recent = frame[i];
        const double delayed = std::lerp(static_cast<double>(frame[i - lag]),
                                         static_cast<double>(frame[i - lag - 1]),
                                         period - lag);
        recentSum += recent;
        delayedSum += delayed;
        recentSquares += recent * recent;
        delayedSquares += delayed * delayed;
        products += recent * delayed;
    }
    const double recentEnergy = recentSquares - recentSum * recentSum / count;
    const double delayedEnergy = delayedSquares - delayedSum * delayedSum / count;
    const double covariance = products - recentSum * delayedSum / count;
    // Center and normalize so DC and a decaying envelope do not dominate.
    return recentEnergy > 1e-9 * count && delayedEnergy > 1e-9 * count &&
           covariance > 0.7 * std::sqrt(recentEnergy * delayedEnergy);
}
}

AudioCapture::AudioCapture(QObject* parent)
    : QObject(parent), pitchRing_(kWindowSamples, 0.0f) {
    clock_.start();
    measureTimer_.setInterval(65);
    connect(&measureTimer_, &QTimer::timeout,
            this, &AudioCapture::updateMeasurements);
    measureTimer_.start();
}

AudioCapture::~AudioCapture() { stopSource(); }

bool AudioCapture::start(const QAudioDevice& device, int channel) {
    stop();
    if (device.isNull()) {
        emit errorOccurred("No audio input device selected.");
        return false;
    }

    // Preserve the advertised multichannel layout rather than requesting a mono downmix.
    QAudioFormat preferred;
    preferred.setSampleRate(48000);
    preferred.setChannelCount(std::max(1, device.maximumChannelCount()));
    preferred.setSampleFormat(QAudioFormat::Float);
    if (device.isFormatSupported(preferred)) {
        format_ = preferred;
    } else {
        preferred.setSampleFormat(QAudioFormat::Int16);
        format_ = device.isFormatSupported(preferred)
            ? preferred : device.preferredFormat();
    }
    if (!format_.isValid() || format_.sampleRate() < kAnalysisRate ||
        format_.bytesPerFrame() == 0) {
        emit errorOccurred("Selected input has no supported audio format.");
        return false;
    }

    inputChannel_ = strings::effectiveInputChannel(channel, format_.channelCount());
    channelSamples_.resize(format_.channelCount());
    source_ = std::make_unique<QAudioSource>(device, format_);
    // Keep the platform-specific buffer moderately small; the analysis window
    // determines detection latency and can be optimized independently.
    source_->setBufferSize(format_.bytesForFrames(format_.sampleRate() / 12));
    input_ = source_->start();
    using AudioState = decltype(source_->state());
    if (!input_ || source_->state() == AudioState::StoppedState) {
        emit errorOccurred("Could not open audio input. Check microphone permission and device availability.");
        stopSource();
        return false;
    }
    connect(input_, &QIODevice::readyRead, this, &AudioCapture::consumeAudio);
    // Derive enum types from the API to support both Qt 6.5's QAudio and
    // Qt 6.7+'s QtAudio namespace.
    openedAtMs_ = clock_.elapsed();
    connect(source_.get(), &QAudioSource::stateChanged, this,
            [this](AudioState state) {
        if (state == AudioState::StoppedState && source_) {
            input_ = nullptr;
            openedAtMs_ = -1;
            stalled_ = false;
            partialFrame_.clear();
            resetAnalysis();
            emit errorOccurred("Audio input stopped unexpectedly. Choose another device or check permissions.");
        }
    });
    consumeAudio(); // Drain any bytes queued before readyRead was connected.
    return true;
}

void AudioCapture::stopSource() {
    if (source_) {
        // Intentional shutdown must not be reported as a transport failure.
        disconnect(source_.get(), nullptr, this, nullptr);
        source_->stop();
        source_.reset();
    }
    input_ = nullptr;
    openedAtMs_ = -1;
    stalled_ = false;
}

void AudioCapture::stop() {
    stopSource();
    format_ = QAudioFormat{};
    partialFrame_.clear();
    channelSamples_.clear();
    resetAnalysis();
}

void AudioCapture::resetPitchWindow() {
    ringWrite_ = 0;
    ringCount_ = 0;
    prefilter_.reset();
    resamplePhase_ = 0.0;
    previousFilteredSample_ = 0.0;
    hasPreviousFilteredSample_ = false;
    framesSinceLastEstimate_ = 0;
}

void AudioCapture::resetAnalysis() {
    resetPitchWindow();
    sumSquares_ = 0.0;
    blockSamples_ = 0;
    peak_ = 0.0;
    clipping_ = false;
    smoothedHz_ = 0.0;
    lastAudioMs_ = -1;
    lastPitchMs_ = -1;
    gateOpen_ = false;
    emit pitchReady(0, 0);
    emit levelReady(-120, -120, false);
}

void AudioCapture::acceptSample(float sample) {
    const double sampleRate = static_cast<double>(format_.sampleRate());
    const double filtered = prefilter_.process(sample, format_.sampleRate());
    resamplePhase_ += kAnalysisRate;
    if (resamplePhase_ >= sampleRate) {
        resamplePhase_ -= sampleRate;
        // Phase remaining after the crossing is the fraction of the interval
        // between the desired output instant and this input sample.
        const double output = hasPreviousFilteredSample_
            ? std::lerp(filtered, previousFilteredSample_, resamplePhase_ / kAnalysisRate)
            : filtered;
        pitchRing_[ringWrite_] = static_cast<float>(output);
        ringWrite_ = (ringWrite_ + 1) % pitchRing_.size();
        ringCount_ = std::min(ringCount_ + 1, pitchRing_.size());
        // Only the readiness threshold matters. Keep closed-gate sessions
        // bounded even when no estimate is made for days.
        if (framesSinceLastEstimate_ < kAnalysisRate / 100)
            ++framesSinceLastEstimate_;
    }
    previousFilteredSample_ = filtered;
    hasPreviousFilteredSample_ = true;
}

void AudioCapture::consumeAudio() {
    if (!input_ || format_.bytesPerFrame() <= 0) return;
    processBytes(input_->readAll(), clock_.elapsed());
}

void AudioCapture::processBytes(const QByteArray& bytes, qint64 nowMs) {
    if (format_.bytesPerFrame() <= 0) return;
    // A genuine transport gap invalidates the old analysis window, even when
    // readyRead resumes before the next UI timer tick. Preserve byte alignment.
    if (!bytes.isEmpty() && lastAudioMs_ >= 0 &&
        nowMs - lastAudioMs_ >= kInputTimeoutMs) resetAnalysis();
    partialFrame_.append(bytes);
    const qsizetype bytesPerFrame = format_.bytesPerFrame();
    const qsizetype bytesPerSample = format_.bytesPerSample();
    const qsizetype available = (partialFrame_.size() / bytesPerFrame) * bytesPerFrame;
    if (available <= 0) return;
    lastAudioMs_ = nowMs;
    if (stalled_) {
        stalled_ = false;
        emit inputStalled(false);
    }

    const char* data = partialFrame_.constData();
    for (qsizetype offset = 0; offset < available; offset += bytesPerFrame) {
        for (int ch = 0; ch < format_.channelCount(); ++ch)
            channelSamples_[ch] = format_.normalizedSampleValue(data + offset + ch * bytesPerSample);
        const auto frame = strings::selectInputFrame(channelSamples_, inputChannel_);
        const float sample = frame.sample;
        sumSquares_ += static_cast<double>(sample) * sample;
        ++blockSamples_;
        peak_ = std::max(peak_, frame.peak);
        clipping_ = clipping_ || frame.clipped || !frame.valid;
        acceptSample(sample);
    }
    partialFrame_.remove(0, available);
}

void AudioCapture::clearPitch() {
    smoothedHz_ = 0.0;
    lastPitchMs_ = -1;
    gateOpen_ = false;
    emit pitchReady(0, 0);
}

void AudioCapture::rejectPitch(qint64 nowMs) {
    // One uncertain estimate or a short level dip must not blink the readout.
    // This deadline is measured from the last valid estimate, never extended
    // by further failures, so a dead signal cannot stay on screen indefinitely.
    if (lastPitchMs_ < 0 || nowMs - lastPitchMs_ >= kPitchHoldMs) clearPitch();
}

void AudioCapture::updateMeasurements() {
    if (!source_) return; // stop()/resetAnalysis() already clears the display.
    consumeAudio(); // readyRead and the GUI timer need not arrive in lockstep.
    updateMeasurementsAt(clock_.elapsed());
}

void AudioCapture::updateMeasurementsAt(qint64 nowMs) {
    const auto lastActivity = lastAudioMs_ >= 0 ? lastAudioMs_ : openedAtMs_;
    if (lastActivity >= 0 && nowMs - lastActivity >= kInputTimeoutMs) {
        if (!stalled_) {
            resetAnalysis();
            stalled_ = true;
            emit inputStalled(true);
        }
        return;
    }
    if (blockSamples_ == 0) {
        // No new packet is different from a packet containing silence.
        // Keep the last meter value until the transport timeout expires.
        rejectPitch(nowMs);
        return;
    }
    const double rms = std::sqrt(sumSquares_ / blockSamples_);
    const double rmsDb = 20.0 * std::log10(std::max(1e-9, rms));
    const double peakDb = 20.0 * std::log10(std::max(1e-9, peak_));
    const bool clipped = clipping_;
    sumSquares_ = 0.0;
    blockSamples_ = 0;
    peak_ = 0.0;
    clipping_ = false;
    emit levelReady(rmsDb, peakDb, clipped);

    if (clipped) {
        // Require a fresh window so the next clean packet cannot revive
        // an estimate from samples collected before or during clipping.
        resetPitchWindow();
        clearPitch();
        return;
    }
    // Small hysteresis prevents repeated gate opening/closing near MIN.
    const double gateThreshold = minimumLevelDb_ - (gateOpen_ ? 3.0 : 0.0);
    if (rmsDb < gateThreshold || ringCount_ < pitchRing_.size()) {
        rejectPitch(nowMs);
        return;
    }
    gateOpen_ = true;
    // Avoid reanalyzing the same buffer when the capture source stalls.
    if (framesSinceLastEstimate_ < kAnalysisRate / 100) {
        rejectPitch(nowMs);
        return;
    }
    framesSinceLastEstimate_ = 0;

    std::vector<float> frame(pitchRing_.size());
    for (std::size_t i = 0; i < frame.size(); ++i)
        frame[i] = pitchRing_[(ringWrite_ + i) % pitchRing_.size()];

    const auto estimate = detector_.estimate(frame, kAnalysisRate, 25.0, 700.0);
    if (!estimate.valid || !recentSamplesSupportPitch(frame, kAnalysisRate, estimate.hz)) {
        rejectPitch(nowMs);
        return;
    }
    // Light smoothing only for nearby successive estimates; switching strings
    // intentionally jumps to the new absolute pitch rather than sweeping.
    if (smoothedHz_ > 0 &&
        std::abs(1200.0 * std::log2(estimate.hz / smoothedHz_)) < 230.0)
        smoothedHz_ *= std::pow(estimate.hz / smoothedHz_, 0.45);
    else
        smoothedHz_ = estimate.hz;
    lastPitchMs_ = nowMs;
    emit pitchReady(smoothedHz_, estimate.confidence);
}

bool AudioCapture::setInputChannel(int channel) {
    if (!source_ || channel < 0 || channel >= format_.channelCount()) return false;
    if (channel != inputChannel_) {
        inputChannel_ = channel;
        // Keep the transport timestamp and partial PCM frame across a channel change.
        const auto lastActivity = lastAudioMs_;
        resetAnalysis();
        lastAudioMs_ = lastActivity;
    }
    return true;
}
