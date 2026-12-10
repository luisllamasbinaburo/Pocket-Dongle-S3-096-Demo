// Copyright (c) 2026 Luis Llamas. SPDX-License-Identifier: AGPL-3.0-only
// Minimal host rasterizer for the operations used by DemoView.cpp.
#pragma once
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <vector>

#define PROGMEM
#include "Font16.c"
#include "glcdfont.c"
#undef PROGMEM

constexpr uint16_t TFT_BLACK = 0x0000;
constexpr uint16_t TFT_WHITE = 0xFFFF;
constexpr uint16_t TFT_DARKGREY = 0x7BEF;
constexpr int TC_DATUM = 1;

class TFT_eSPI {};

class TFT_eSprite {
public:
    explicit TFT_eSprite(TFT_eSPI*) {}
    void setColorDepth(int) {}
    void* createSprite(int width, int height) {
        width_ = width; height_ = height;
        pixels.assign(static_cast<size_t>(width) * height, 0);
        return pixels.data();
    }
    void fillSprite(uint16_t color) { std::fill(pixels.begin(), pixels.end(), color); }
    void drawPixel(int x, int y, uint16_t color) {
        if (x >= 0 && x < width_ && y >= 0 && y < height_)
            pixels[static_cast<size_t>(y) * width_ + x] = color;
    }
    void drawFastHLine(int x, int y, int width, uint16_t color) {
        for (int i = 0; i < width; ++i) drawPixel(x + i, y, color);
    }
    void fillCircle(int cx, int cy, int radius, uint16_t color) {
        for (int y = -radius; y <= radius; ++y)
            for (int x = -radius; x <= radius; ++x)
                if (x * x + y * y <= radius * radius) drawPixel(cx + x, cy + y, color);
    }
    void drawRoundRect(int x, int y, int width, int height, int radius, uint16_t color) {
        drawFastHLine(x + radius, y, width - 2 * radius, color);
        drawFastHLine(x + radius, y + height - 1, width - 2 * radius, color);
        for (int row = radius; row < height - radius; ++row) {
            drawPixel(x, y + row, color);
            drawPixel(x + width - 1, y + row, color);
        }
        int cx = radius, cy = 0, error = 1 - radius;
        while (cx >= cy) {
            for (int sx : {-1, 1}) for (int sy : {-1, 1}) {
                const int centerX = sx < 0 ? x + radius : x + width - radius - 1;
                const int centerY = sy < 0 ? y + radius : y + height - radius - 1;
                drawPixel(centerX + sx * cx, centerY + sy * cy, color);
                drawPixel(centerX + sx * cy, centerY + sy * cx, color);
            }
            ++cy;
            if (error < 0) error += 2 * cy + 1;
            else { --cx; error += 2 * (cy - cx) + 1; }
        }
    }
    void setTextDatum(int datum) { datum_ = datum; }
    void setTextColor(uint16_t foreground, uint16_t background) {
        foreground_ = foreground; background_ = background;
    }
    void drawString(const char* text, int x, int y, int face) {
        int width = 0;
        for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text); *p; ++p)
            width += face == 2 ? widtbl_f16[(*p >= 32 && *p <= 127 ? *p : 32) - 32] : 6;
        if (datum_ == TC_DATUM) x -= width / 2;
        for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text); *p; ++p) {
            const unsigned code = *p >= 32 && *p <= 127 ? *p : 32;
            const int advance = face == 2 ? widtbl_f16[code - 32] : 6;
            const int height = face == 2 ? 16 : 8;
            for (int row = 0; row < height; ++row) for (int column = 0; column < advance; ++column) {
                bool set = false;
                if (face == 2) {
                    const int stride = (advance + 6) / 8;
                    set = column < stride * 8 &&
                          (chrtbl_f16[code - 32][row * stride + column / 8] & (0x80 >> (column % 8)));
                } else if (column < 5) {
                    set = (font[code * 5 + column] & (1u << row)) != 0;
                }
                drawPixel(x + column, y + row, set ? foreground_ : background_);
            }
            x += advance;
        }
    }
    std::vector<uint16_t> pixels;

private:
    int width_ = 0, height_ = 0, datum_ = TC_DATUM;
    uint16_t foreground_ = TFT_WHITE, background_ = TFT_BLACK;
};
