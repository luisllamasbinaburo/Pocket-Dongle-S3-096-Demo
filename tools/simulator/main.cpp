// Copyright (c) 2026 Luis Llamas. SPDX-License-Identifier: AGPL-3.0-only
#include "DemoState.h"
#include "DemoView.h"
#include "GifWriter.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>

namespace fs = std::filesystem;
constexpr int PreviewWidth = 184;
constexpr int PreviewHeight = 104;
constexpr int PreviewScale = 4;

uint32_t rgb888(uint16_t color) {
    return ((color >> 11) * 255 / 31 << 16) |
           (((color >> 5) & 63) * 255 / 63 << 8) | ((color & 31) * 255 / 31);
}

std::vector<uint16_t> preview(const TFT_eSprite& screen) {
    std::vector<uint16_t> pixels(PreviewWidth * PreviewHeight, 0x10A3);
    for (int y = 6; y < PreviewHeight - 6; ++y)
        for (int x = 6; x < PreviewWidth - 6; ++x) {
            pixels[y * PreviewWidth + x] = 0x2104;
            if (x >= 12 && x < 172 && y >= 12 && y < 92)
                pixels[y * PreviewWidth + x] = screen.pixels[(y - 12) * 160 + x - 12];
        }
    return pixels;
}

void writePpm(const fs::path& path, const std::vector<uint16_t>& pixels) {
    std::ofstream out(path, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot create " + path.string());
    out << "P6\n" << PreviewWidth * PreviewScale << ' '
        << PreviewHeight * PreviewScale << "\n255\n";
    for (int y = 0; y < PreviewHeight * PreviewScale; ++y)
        for (int x = 0; x < PreviewWidth * PreviewScale; ++x) {
            const uint32_t color = rgb888(pixels[(y / PreviewScale) * PreviewWidth + x / PreviewScale]);
            const unsigned char channels[] = {
                static_cast<unsigned char>(color >> 16),
                static_cast<unsigned char>(color >> 8), static_cast<unsigned char>(color)};
            out.write(reinterpret_cast<const char*>(channels), 3);
        }
    if (!out) throw std::runtime_error("Incomplete preview output");
}

int main(int argc, char** argv) try {
    const fs::path output = argc > 1 ? argv[1] : "docs/images";
    fs::create_directories(output);
    TFT_eSPI graphics;
    TFT_eSprite screen(&graphics);
    screen.createSprite(config::ScreenWidth, config::ScreenHeight);
    DemoState state;
    state.begin(0);

    const std::vector<uint16_t> colors = {
        TFT_BLACK, TFT_WHITE, TFT_DARKGREY, 0x10A3, 0x2104,
        config::AccentColors[0], config::AccentColors[1],
        config::AccentColors[2], config::AccentColors[3]};
    std::vector<uint32_t> palette;
    std::map<uint16_t, uint8_t> indices;
    for (unsigned i = 0; i < colors.size(); ++i) {
        palette.push_back(rgb888(colors[i]));
        indices[colors[i]] = static_cast<uint8_t>(i);
    }
    GifWriter gif;
    if (!gif.Open((output / "demo.gif").string().c_str(), PreviewWidth, PreviewHeight, PreviewScale, palette))
        throw std::runtime_error("Cannot create demo.gif");

    const char* snapshots[] = {"cyan.ppm", "green.ppm", "orange.ppm", "magenta.ppm"};
    for (uint32_t now = 0; now < 8000; now += 5) {
        const bool button = now >= 2000 && now % 2000 < 100;
        state.update(now, button);
        if (now % 40) continue;
        drawDemo(screen, state);
        const auto pixels = preview(screen);
        std::vector<uint8_t> indexed;
        indexed.reserve(pixels.size());
        for (uint16_t color : pixels) indexed.push_back(indices.at(color));
        gif.AddFrame(indexed, 4);
        if (now % 2000 == 200) writePpm(output / snapshots[state.colorIndex()], pixels);
    }
    gif.Close();
    if (state.colorIndex() != 3 || state.ballX() < config::BallMinX || state.ballX() > config::BallMaxX)
        throw std::runtime_error("Preview script did not reach the expected final state");
    std::cout << "Generated 8 seconds / 200 frames, four accent-color previews: " << output << '\n';
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
