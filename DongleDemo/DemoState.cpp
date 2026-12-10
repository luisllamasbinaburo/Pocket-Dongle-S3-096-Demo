// Copyright (c) 2026 Luis Llamas. SPDX-License-Identifier: Apache-2.0
#include "DemoState.h"

void DemoState::begin(uint32_t now) {
    lastFrame_ = buttonChangedAt_ = now;
    phase_ = config::BallInitialX - config::BallMinX;
    colorIndex_ = 0;
    rawButton_ = stableButton_ = false;
}

bool DemoState::update(uint32_t now, bool buttonDown) {
    const uint32_t steps = (now - lastFrame_) / config::FrameIntervalMs;
    if (steps) {
        // Reflect a moving phase at the endpoints; even a delayed frame stays in bounds.
        constexpr unsigned period = 2 * (config::BallMaxX - config::BallMinX);
        phase_ = (phase_ + (steps % period) * config::BallStep) % period;
        lastFrame_ += steps * config::FrameIntervalMs;
    }
    if (buttonDown != rawButton_) {
        rawButton_ = buttonDown;
        buttonChangedAt_ = now;
    }
    if (rawButton_ != stableButton_ && now - buttonChangedAt_ >= config::DebounceMs) {
        stableButton_ = rawButton_;
        if (stableButton_) {
            colorIndex_ = (colorIndex_ + 1) % config::AccentCount;
            return true;
        }
    }
    return false;
}

int DemoState::ballX() const {
    constexpr unsigned range = config::BallMaxX - config::BallMinX;
    return config::BallMinX + (phase_ <= range ? phase_ : 2 * range - phase_);
}
