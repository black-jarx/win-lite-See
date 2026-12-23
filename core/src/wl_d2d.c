#include "wl_d2d.h"
#include <stdlib.h>

size_t wl_char_indices_to_utf16_ranges(const char *s, const size_t *idx, size_t n, WlUtf16Range *out, size_t cap) {
    if (!s || !idx || n == 0 || !out || cap == 0) return 0;
    size_t on = 0, mp = 0, ci = 0; uint32_t u16 = 0;
    const unsigned char *p = (const unsigned char *)s;
    while (*p) {
        uint32_t cp = *p; size_t step = 1;
        if ((*p & 0xE0) == 0xC0 && p[1]) { cp = ((*p & 0x1F) << 6) | (p[1] & 0x3F); step = 2; }
        else if ((*p & 0xF0) == 0xE0 && p[1] && p[2]) { cp = ((*p & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F); step = 3; }
        else if ((*p & 0xF8) == 0xF0 && p[1] && p[2] && p[3]) { cp = ((*p & 0x07) << 18) | ((p[1] & 0x3F) << 12) | ((p[2] & 0x3F) << 6) | (p[3] & 0x3F); step = 4; }
        uint32_t ul = cp >= 0x10000u ? 2u : 1u;
        while (mp < n && idx[mp] < ci) mp++;
        if (mp < n && idx[mp] == ci) {
            if (on > 0 && out[on - 1].start + out[on - 1].len == u16) out[on - 1].len += ul;
            else if (on < cap) { out[on].start = u16; out[on].len = ul; on++; }
            mp++;
        }
        u16 += ul; ci++; p += step;
    }
    return on;
}
void wl_icon_pixels_free(WlIconPixels *px) { if (!px) return; free(px->bgra); free(px); }
