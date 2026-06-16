#pragma once

#define LGFX_USE_V1
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device
{
  lgfx::Panel_ILI9341 _panel_instance; // ILI9341を使用
  lgfx::Bus_SPI       _bus_instance;
  lgfx::Light_PWM     _light_instance; // バックライト制御用

public:
  LGFX(void)
  {
    { // バス設定
      auto cfg = _bus_instance.config();
      cfg.spi_host   = 1;
      cfg.spi_mode   = 0;
      // ★ブレッドボード環境でのノイズ対策のため、通信速度を20MHzに下げています
      cfg.freq_write = 80000000; 
      cfg.pin_sclk   = 10;
      cfg.pin_miso   = -1;
      cfg.pin_mosi   = 11;
      cfg.pin_dc     = 15;
      _bus_instance.config(cfg);
      _panel_instance.setBus(&_bus_instance);
    }

    { // パネル設定
      auto cfg = _panel_instance.config();
      cfg.pin_cs           = 13;
      cfg.pin_rst          = 14;
      cfg.panel_width      = 240;
      cfg.panel_height     = 320;
      cfg.offset_x         = 0;
      cfg.offset_y         = 0;
      cfg.invert           = false;
      cfg.rgb_order        = false;
      _panel_instance.config(cfg);
    }

    { // バックライト設定
      auto cfg = _light_instance.config();
      cfg.pin_bl      = 22; // バックライト接続ピン
      cfg.pwm_channel = 0;  // PWMチャンネル
      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance);
    }

    setPanel(&_panel_instance);
  }
};