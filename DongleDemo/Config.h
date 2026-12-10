// Copyright (c) 2026 Luis Llamas. SPDX-License-Identifier: Apache-2.0
#pragma once
#include <stdint.h>

namespace config {
// Pocket Dongle-S3-0.96 wiring from the manufacturer's sample package.
constexpr int LcdClock = 10;
constexpr int LcdMosi = 11;
constexpr int LcdCs = 12;
constexpr int LcdDc = 13;
constexpr int LcdReset = 14;
constexpr int BootButton = 0;
constexpr int ScreenWidth = 160;
constexpr int ScreenHeight = 80;
constexpr int ColumnOffset = 1;
constexpr int RowOffset = 26;
constexpr uint32_t SpiFrequency = 40000000;

constexpr uint32_t FrameIntervalMs = 25;
constexpr uint32_t DebounceMs = 30;
constexpr uint32_t SerialIntervalMs = 2000;
constexpr int BallMinX = 10;
constexpr int BallMaxX = 149;
constexpr int BallInitialX = 20;
constexpr int BallStep = 2;
constexpr int BallY = 48;
constexpr int BallRadius = 5;
constexpr uint16_t AccentColors[] = {0x07FF, 0x07E0, 0xFDA0, 0xF81F};
constexpr unsigned AccentCount = sizeof(AccentColors) / sizeof(AccentColors[0]);
constexpr const char* Greeting = "Hello, ESP32!";
static_assert(FrameIntervalMs > 0, "The animation interval must be positive.");
static_assert(BallMaxX > BallMinX, "The ball needs a non-empty travel range.");
static_assert(BallInitialX >= BallMinX && BallInitialX <= BallMaxX,
              "The starting position must be within the travel range.");
static_assert(AccentCount > 0, "At least one accent color is required.");
} // namespace config
