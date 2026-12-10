// Copyright (c) 2026 Luis Llamas. SPDX-License-Identifier: Apache-2.0
#include "Display.h"
#include "Config.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "freertos/semphr.h"
#include "src/bsp_lcd/esp_lcd_st7735.h"

namespace {
// TFT_eSPI only draws into RAM. esp_lcd owns the physical SPI bus.
TFT_eSPI graphics;
TFT_eSprite frame(&graphics);
esp_lcd_panel_handle_t panel = nullptr;
SemaphoreHandle_t transferDone = nullptr;

bool onTransferDone(esp_lcd_panel_io_handle_t,
                    esp_lcd_panel_io_event_data_t*, void*) {
    BaseType_t wake = pdFALSE;
    xSemaphoreGiveFromISR(transferDone, &wake);
    return wake == pdTRUE;
}
} // namespace

void display::begin() {
    transferDone = xSemaphoreCreateBinary();
    ESP_ERROR_CHECK(transferDone ? ESP_OK : ESP_ERR_NO_MEM);
    spi_bus_config_t bus = ST7735_PANEL_BUS_SPI_CONFIG(
        config::LcdClock, config::LcdMosi, config::ScreenWidth * config::ScreenHeight * 2);
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &bus, SPI_DMA_CH_AUTO));
    esp_lcd_panel_io_spi_config_t ioConfig = ST7735_PANEL_IO_SPI_CONFIG(
        static_cast<gpio_num_t>(config::LcdCs), static_cast<gpio_num_t>(config::LcdDc),
        onTransferDone, nullptr);
    ioConfig.pclk_hz = config::SpiFrequency;
    ioConfig.trans_queue_depth = 1;
    esp_lcd_panel_io_handle_t io = nullptr;
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi(
        (esp_lcd_spi_bus_handle_t)SPI2_HOST, &ioConfig, &io));
    esp_lcd_panel_dev_config_t panelConfig = {};
    panelConfig.reset_gpio_num = static_cast<gpio_num_t>(config::LcdReset);
    panelConfig.rgb_ele_order = LCD_RGB_ELEMENT_ORDER_BGR;
    panelConfig.bits_per_pixel = 16;
    ESP_ERROR_CHECK(esp_lcd_new_panel_st7735(io, &panelConfig, &panel));
    ESP_ERROR_CHECK(esp_lcd_panel_reset(panel));
    ESP_ERROR_CHECK(esp_lcd_panel_init(panel));
    ESP_ERROR_CHECK(esp_lcd_panel_invert_color(panel, true));
    ESP_ERROR_CHECK(esp_lcd_panel_set_gap(panel, config::ColumnOffset, config::RowOffset));
    ESP_ERROR_CHECK(esp_lcd_panel_swap_xy(panel, true));
    ESP_ERROR_CHECK(esp_lcd_panel_mirror(panel, false, true));
    ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel, true));
    frame.setColorDepth(16);
    ESP_ERROR_CHECK(frame.createSprite(config::ScreenWidth, config::ScreenHeight)
                        ? ESP_OK : ESP_ERR_NO_MEM);
}

TFT_eSprite& display::canvas() { return frame; }

void display::present() {
    // A 16-bit TFT_eSprite already stores RGB565 pixels in wire byte order.
    ESP_ERROR_CHECK(esp_lcd_panel_draw_bitmap(
        panel, 0, 0, config::ScreenWidth, config::ScreenHeight, frame.getPointer()));
    // Do not redraw the buffer while SPI DMA is reading it.
    ESP_ERROR_CHECK(xSemaphoreTake(transferDone, pdMS_TO_TICKS(1000)) == pdTRUE
                        ? ESP_OK : ESP_ERR_TIMEOUT);
}
