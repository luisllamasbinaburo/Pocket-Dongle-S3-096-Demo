// Copyright (c) 2026 Luis Llamas. SPDX-License-Identifier: Apache-2.0
#pragma once
#include <TFT_eSPI.h>

namespace display {
void begin();
TFT_eSprite& canvas();
void present();
} // namespace display
