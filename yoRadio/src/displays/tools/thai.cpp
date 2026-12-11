#include "thai.h"
#ifdef THAI_FONT
#include "thai_font.h"

bool thaiCombining(uint8_t c) {
  return c == 0xD1 || (c >= 0xD4 && c <= 0xDA) || (c >= 0xE7 && c <= 0xEE);
}
size_t thaiColumns(const char* s) {
  size_t n = 0;
  for (; *s; s++) if (!thaiCombining((uint8_t)*s)) n++;
  return n;
}
size_t thaiIndex(const char* s, size_t col) {
  size_t i = 0, n = 0;
  for (; s[i]; i++)
    if (!thaiCombining((uint8_t)s[i]) && n++ == col) break;
  return i;
}
void thaiTruncate(char* s, size_t cols) { s[thaiIndex(s, cols)] = 0; }

uint16_t thaiLineHeight(uint8_t size) {
  return size == 2 ? 19 : size == 3 ? 29 : size * 8;
}

void utf8ToTis620(const char* in, char* out, size_t outsize, bool uppercase) {
  const uint8_t* p = (const uint8_t*)in;
  size_t n = 0;
  while (*p && n + 2 < outsize) {
    if (*p < 0x80) {
      if (*p == '\r' || *p == '\n') out[n++] = ' ';   // never start a second line
      else out[n++] = uppercase ? toupper(*p) : *p;
      p++;
    } else if (p[0] == 0xE0 && (p[1] == 0xB8 || p[1] == 0xB9) && (p[2] & 0xC0) == 0x80) {
      uint16_t cp = 0x0E00 + (p[1] == 0xB9 ? 0x40 : 0) + (p[2] & 0x3F);
      p += 3;
      if (cp == 0x0E33) {                       // SARA AM = NIKHAHIT + SARA AA
        uint8_t last = n ? (uint8_t)out[n - 1] : 0;
        if (last >= 0xE8 && last <= 0xEB) {     // nikhahit goes below the tone mark
          out[n - 1] = 0xED; out[n++] = last;
        } else out[n++] = 0xED;
        out[n++] = 0xD2;
      } else if (cp >= 0x0E01 && cp <= 0x0E5B) {
        out[n++] = cp - 0x0E00 + 0xA0;
      }
    } else {                                    // unsupported character
      out[n++] = '?';
      p++;
      while ((*p & 0xC0) == 0x80) p++;
    }
  }
  out[n] = 0;
}

static bool validUtf8(const uint8_t* p) {
  while (*p) {
    int more = *p < 0x80 ? 0 : (*p >= 0xC2 && *p <= 0xDF) ? 1 :
               (*p & 0xF0) == 0xE0 ? 2 : (*p >= 0xF0 && *p <= 0xF4) ? 3 : -1;
    if (more < 0) return false;
    p++;
    while (more--) if ((*p++ & 0xC0) != 0x80) return false;
  }
  return true;
}

void tis620MetaToUtf8(char* buf, size_t size) {
  if (validUtf8((const uint8_t*)buf)) return;
  bool pair = false;                            // Thai text has runs of high bytes
  for (size_t i = 0; buf[i] && buf[i + 1]; i++)
    if ((uint8_t)buf[i] >= 0xA1 && (uint8_t)buf[i + 1] >= 0xA1) { pair = true; break; }
  if (!pair) return;                            // probably Latin-1
  char* src = strdup(buf);
  if (!src) return;
  size_t n = 0;
  for (const uint8_t* p = (const uint8_t*)src; *p && n + 4 <= size; p++) {
    if (*p < 0x80) buf[n++] = *p;
    else if ((*p >= 0xA1 && *p <= 0xDA) || (*p >= 0xDF && *p <= 0xFB)) {
      uint16_t cp = 0x0E00 + *p - 0xA0;
      buf[n++] = 0xE0;
      buf[n++] = 0x80 | ((cp >> 6) & 0x3F);
      buf[n++] = 0x80 | (cp & 0x3F);
    } else buf[n++] = '?';
  }
  buf[n] = 0;
  free(src);
}

void thaiPrintChar(Adafruit_GFX& g, int16_t x, int16_t y, uint8_t c,
                   uint16_t fg, uint16_t bg, uint8_t size) {
  bool big  = size == 2 || size == 3;
  int  cw   = 6 * size, lh = thaiLineHeight(size);
  bool opaque = fg != bg;

  if (c < 0xA1) {                               // ASCII / icons: built-in font
    int off = big ? size : 0;                   // align baseline with Thai
    g.drawChar(x, y + off, c, fg, bg, size);
    if (opaque) {
      g.startWrite();
      for (int row = 0; row < lh; row++)
        if (row < off || row >= off + 8 * size)
          for (int col = 0; col < cw; col++) g.writePixel(x + col, y + row, bg);
      g.endWrite();
    }
    return;
  }
  if (!big || c > 0xFB) {                       // too small for Thai
    if (!thaiCombining(c)) g.drawChar(x, y, '?', fg, bg, size);
    return;
  }
  const uint16_t* glyph = size == 2 ? thaiFont16[c - 0xA1] : thaiFont24[c - 0xA1];
  int sw = size == 2 ? THAI16_W : THAI24_W;
  bool mark = thaiCombining(c);                 // marks are drawn transparently
  int drop = c == 0xED ? size + 1 : 0;           // keep SARA AM ring under tone marks
  g.startWrite();
  for (int row = 0; row < lh; row++)
    for (int col = 0; col < cw; col++) {
      bool on = row >= drop && (glyph[row - drop] & (0x8000 >> (col * sw / cw)));
      if (on) g.writePixel(x + col, y + row, fg);
      else if (opaque && !mark) g.writePixel(x + col, y + row, bg);
    }
  g.endWrite();
}
#endif
