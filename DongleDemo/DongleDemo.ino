// Copyright (c) 2026 Luis Llamas. SPDX-License-Identifier: Apache-2.0
#include <Arduino.h>
#include "Config.h"
#include "DemoState.h"
#include "DemoView.h"
#include "Display.h"

DemoState demo;
uint32_t lastRender = 0;
uint32_t lastReport = 0;

void setup() {
    Serial.begin(115200);
    pinMode(config::BootButton, INPUT_PULLUP);
    display::begin();
    demo.begin(millis());
    drawDemo(display::canvas(), demo);
    display::present();
    lastRender = lastReport = millis();
    Serial.println("DONGLE_DEMO_READY: Pocket Dongle-S3-0.96, 160x80");
}

void loop() {
    const uint32_t now = millis();
    if (demo.update(now, digitalRead(config::BootButton) == LOW)) {
        Serial.printf("Color changed: %u\n", demo.colorIndex());
    }
    if (now - lastRender >= config::FrameIntervalMs) {
        lastRender = now;
        drawDemo(display::canvas(), demo);
        display::present();
    }
    if (now - lastReport >= config::SerialIntervalMs) {
        lastReport = now;
        Serial.printf("DONGLE_DEMO_OK uptime=%lu s color=%u\n",
                      static_cast<unsigned long>(now / 1000), demo.colorIndex());
    }
    delay(1);
}
