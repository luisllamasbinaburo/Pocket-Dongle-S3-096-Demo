// Copyright (c) 2026 Luis Llamas. SPDX-License-Identifier: Apache-2.0
#pragma once
#include "Config.h"

class DemoState {
public:
    void begin(uint32_t now);
    // Returns true when a stable press changes the accent color.
    bool update(uint32_t now, bool buttonDown);
    int ballX() const;
    unsigned colorIndex() const { return colorIndex_; }
    uint16_t accent() const { return config::AccentColors[colorIndex_]; }

private:
    uint32_t lastFrame_ = 0;
    uint32_t buttonChangedAt_ = 0;
    unsigned phase_ = config::BallInitialX - config::BallMinX;
    unsigned colorIndex_ = 0;
    bool rawButton_ = false;
    bool stableButton_ = false;
};
