#include "esphome/core/log.h"
#include "esphome/components/display/display.h"
#include "zclock.h"

namespace esphome {
  namespace zclock {
    static const char *TAG = "zclock.component";

    void ZClock::setup() {
      switch (this->mode) {
        case 1:
          digit2 = new Digit(_display, 8, 63 + 1 - 15*1, 2, this->time_color, 10, 9);
          digit3 = new Digit(_display, 8, 63 + 1 - 15*2, 2, this->time_color, 10, 9);
          digit4 = new Digit(_display, 8, 63 - 3 - 15*3, 2, this->time_color, 10, 9);
          digit5 = new Digit(_display, 8, 63 - 3 - 15*4, 2, this->time_color, 10, 9);
          break;
        case 0:
        default:

          digit0 = new Digit(_display, 8, 63 + 1 - 10*1, 11, this->time_color);
          digit1 = new Digit(_display, 8, 63 + 1 - 10*2, 11, this->time_color);
          digit2 = new Digit(_display, 8, 63 - 1 - 10*3, 11, this->time_color);
          digit3 = new Digit(_display, 8, 63 - 1 - 10*4, 11, this->time_color);
          digit4 = new Digit(_display, 8, 63 - 3 - 10*5, 11, this->time_color);
          digit5 = new Digit(_display, 8, 63 - 3 - 10*6, 11, this->time_color);

          date0 = new Digit(_display, 8, 0 + 7*0, 0, this->date_color, 3, 4);
          date1 = new Digit(_display, 8, 0 + 7*1, 0, this->date_color, 3, 4);
          date2 = new Digit(_display, 8, 4 + 7*2, 0, this->date_color, 3, 4);
          date3 = new Digit(_display, 8, 4 + 7*3, 0, this->date_color, 3, 4);
          date4 = new Digit(_display, 8, 8 + 7*4, 0, this->date_color, 3, 4);
          date5 = new Digit(_display, 8, 8 + 7*5, 0, this->date_color, 3, 4);
          date6 = new Digit(_display, 8, 8 + 7*6, 0, this->date_color, 3, 4);
          date7 = new Digit(_display, 8, 8 + 7*7, 0, this->date_color, 3, 4);
          break;
      }
    }

    void ZClock::loop() {

    }

    void ZClock::setTimeColor(esphome::Color color) {
      ESP_LOGD(TAG, "Set Time color to (%d, %d, %d)", color.red, color.green, color.blue);
      if (color.red == 0 && color.green == 0 && color.blue == 0) {
        this->time_color = Color(0, 255, 255);
      } else {
        this->time_color = color;
      }
      if (mode == 0) {
        digit0->setColor(this->time_color);
        digit1->setColor(this->time_color);
      }
      digit2->setColor(this->time_color);
      digit3->setColor(this->time_color);
      digit4->setColor(this->time_color);
      digit5->setColor(this->time_color);

    }

    void ZClock::setDateColor(esphome::Color color) {
      ESP_LOGD(TAG, "Set Date color to (%d, %d, %d)", color.red, color.green, color.blue);
      if (color.red == 0 && color.green == 0 && color.blue == 0) {
        this->date_color = Color(0, 255, 0);
      } else {
        this->date_color = color;
      }
      if (mode == 0) {
        date0->setColor(this->date_color);
        date1->setColor(this->date_color);
        date2->setColor(this->date_color);
        date3->setColor(this->date_color);
        date4->setColor(this->date_color);
        date5->setColor(this->date_color);
        date6->setColor(this->date_color);
        date7->setColor(this->date_color);
      } else if (mode == 1) {
        this->date_color2 = this->date_color.fade_to_black(90);
        this->date_color3 = this->date_color.fade_to_black(120);
        this->date_color4 = this->date_color.fade_to_black(150);
        this->date_color5 = this->date_color.fade_to_black(200);
      }
    }

    void ZClock::display() {
      //_display->filled_rectangle(2, 2, 4, 5, this->time_color);
      //_display->draw_pixel_at(1, 1, esphome::Color(255, 0, 0));
      //_display->line(7, 8, 10, 11, esphome::Color(0, 255, 0));

      uint8_t s0 = 8;
      uint8_t s1 = 8;
      uint8_t m0 = 8;
      uint8_t m1 = 8;
      uint8_t h0 = 8;
      uint8_t h1 = 8;
      uint8_t D0 = 8;
      uint8_t D1 = 8;
      uint8_t M0 = 8;
      uint8_t M1 = 8;
      uint16_t Y0 = 8;
      uint16_t Y1 = 8;
      uint16_t Y2 = 8;
      uint16_t Y3 = 8;
      if (this->_rtc != NULL) {
        auto now = this->_rtc->now();
        if (now.is_valid()) {
          int hh = now.hour;
          int mm = now.minute;
          int ss = now.second;
          int DD = now.day_of_month;
          int MM = now.month;
          int YY = now.year;


          s0 = (uint8_t) ss % 10;
          s1 = (uint8_t) ss / 10;
          m0 = (uint8_t) mm % 10;
          m1 = (uint8_t) mm / 10;
          h0 = (uint8_t) hh % 10;
          h1 = (uint8_t) hh / 10;
          D0 = (uint8_t) DD % 10;
          D1 = (uint8_t) DD / 10;
          M0 = (uint8_t) MM % 10;
          M1 = (uint8_t) MM / 10;
          Y0 = (uint16_t) YY % 10;
          Y1 = (uint16_t) (YY % 100) / 10;
          Y2 = (uint16_t) (YY % 1000) / 100;
          Y3 = (uint16_t) YY / 1000;

          if (DD != this->_prevDD) {
            this->_prevDD = DD;
            if (mode == 1) {
              this->xo = random(0, 5);
              this->yo = random(0, 7);
            } else {
              this->xo = random(0, 2);
              this->yo = random(0, 5);
            }
            ESP_LOGD(TAG, "Set delta (%d, %d)", this->xo, this->yo);
            digit2->setDelta(this->xo, this->yo);
            digit3->setDelta(this->xo, this->yo);
            digit4->setDelta(this->xo, this->yo);
            digit5->setDelta(this->xo, this->yo);

            if (mode == 0) {
              digit0->setDelta(this->xo, this->yo);
              digit1->setDelta(this->xo, this->yo);
              date0->setDelta(this->xo, this->yo);
              date1->setDelta(this->xo, this->yo);
              date2->setDelta(this->xo, this->yo);
              date3->setDelta(this->xo, this->yo);
              date4->setDelta(this->xo, this->yo);
              date5->setDelta(this->xo, this->yo);
              date6->setDelta(this->xo, this->yo);
              date7->setDelta(this->xo, this->yo);
            }
          }

          this->_date_string = (DD < 10 ? "0": "") + String(DD) + "." + (MM < 10 ? "0": "") + String(MM) + "." + String(YY);
        }
      }
      if (mode == 0) {
        digit0->Draw(s0);
        if (digit0->Morphing()) {
          s1 = m0 = m1 = h0 = h1 = 99;
        }
        digit1->Draw(s1);
        digit1->DrawColon();
        if (digit1->Morphing()) {
          m0 = m1 = h0 = h1 = 99;
        }
      }
      digit2->Draw(m0);
      if (digit2->Morphing()) {
        m1 = h0 = h1 = 99;
      }
      digit3->Draw(m1);
      digit3->DrawColon();
      if (digit3->Morphing()) {
        h0 = h1 = 99;
      }
      digit4->Draw(h0);
      if (digit4->Morphing()) {
        h1 = 99;
      }
      digit5->Draw(h1);

      if (mode == 0) {
        date0->Draw(D1);
        date1->Draw(D0);
        date2->DrawDot();
        date2->Draw(M1);
        date3->Draw(M0);
        date4->DrawDot();
        date4->Draw(Y3);
        date5->Draw(Y2);
        date6->Draw(Y1);
        date7->Draw(Y0);
      }

      if (mode == 1) {
        int linepos = 31 - this->yo;
        this->_display->draw_pixel_at(this->xo + 10*s1 + s0, linepos, this->date_color);
        if (10*s1 + s0 > 0) {
          this->_display->draw_pixel_at(this->xo + 10*s1 + s0 - 1, linepos, this->date_color2);
        }
        if (10*s1 + s0 > 1) {
          this->_display->draw_pixel_at(this->xo + 10*s1 + s0 - 2, linepos, this->date_color3);
        }
        if (10*s1 + s0 > 2) {
          this->_display->draw_pixel_at(this->xo + 10*s1 + s0 - 3, linepos, this->date_color4);
        }
        if (10*s1 + s0 > 3) {
          this->_display->line(this->xo, linepos, this->xo + 10*s1 + s0 - 4, linepos, this->date_color5);
        }
        if (10*s1 + s0 < 59) {
          this->_display->line(this->xo + 10*s1 + s0 + 1, linepos, this->xo + 59, linepos, esphome::Color::BLACK);
        }
      }
    }

    void ZClock::dump_config(){
      ESP_LOGCONFIG(TAG, "ZClock component");
    }
  }
}
