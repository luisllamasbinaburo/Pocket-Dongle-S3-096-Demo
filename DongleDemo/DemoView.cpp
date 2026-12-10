// Copyright (c) 2026 Luis Llamas. SPDX-License-Identifier: Apache-2.0
#include "DemoView.h"

void drawDemo(TFT_eSprite& canvas, const DemoState& state) {
    canvas.fillSprite(TFT_BLACK);
    canvas.drawRoundRect(0, 0, config::ScreenWidth, config::ScreenHeight, 5, state.accent());
    canvas.setTextDatum(TC_DATUM);
    canvas.setTextColor(state.accent(), TFT_BLACK);
    canvas.drawString(config::Greeting, 80, 5, 2);
    canvas.setTextColor(TFT_WHITE, TFT_BLACK);
    canvas.drawString("Dongle S3 ready", 80, 25, 1);
    canvas.drawFastHLine(8, 56, 144, TFT_DARKGREY);
    canvas.fillCircle(state.ballX(), config::BallY, config::BallRadius, state.accent());
    canvas.drawString("BOOT: change color", 80, 64, 1);
}
