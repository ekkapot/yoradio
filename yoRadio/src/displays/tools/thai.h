#pragma once
#include "../../core/options.h"
#ifdef THAI_FONT
#include <Arduino.h>
#include <Adafruit_GFX.h>

bool     thaiCombining(uint8_t c);                 // TIS-620 mark that takes no column
size_t   thaiColumns(const char* s);               // visible columns
size_t   thaiIndex(const char* s, size_t col);     // byte offset of a column
void     thaiTruncate(char* s, size_t cols);
uint16_t thaiLineHeight(uint8_t size);
void     utf8ToTis620(const char* in, char* out, size_t outsize, bool uppercase);
void     tis620MetaToUtf8(char* buf, size_t size); // for stations sending TIS-620
void     thaiPrintChar(Adafruit_GFX& g, int16_t x, int16_t y, uint8_t c,
                       uint16_t fg, uint16_t bg, uint8_t size);

// put inside a class derived from Adafruit_GFX
#define THAI_WRITE_METHOD                                                     \
  using Print::write;                                                         \
  size_t write(uint8_t c) override {                                          \
    if (gfxFont || c == '\n' || c == '\r') return Adafruit_GFX::write(c);     \
    if (thaiCombining(c)) {                                                   \
      thaiPrintChar(*this, cursor_x - 6 * textsize_x, cursor_y, c,            \
                    textcolor, textbgcolor, textsize_x);                      \
    } else {                                                                  \
      thaiPrintChar(*this, cursor_x, cursor_y, c,                             \
                    textcolor, textbgcolor, textsize_x);                      \
      cursor_x += 6 * textsize_x;                                             \
    }                                                                         \
    return 1;                                                                 \
  }
#endif
