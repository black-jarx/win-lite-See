#ifndef WL_D2D_H
#define WL_D2D_H
#include "wl_theme.h"
#include <stddef.h>
#include <stdint.h>

typedef struct { uint32_t width, height; uint8_t *bgra; } WlIconPixels;
typedef struct { float x, y; } WlPointF;
typedef struct { float x, y, w, h; } WlRectF;
typedef enum { WL_FONT_REGULAR=0, WL_FONT_MEDIUM, WL_FONT_SEMIBOLD, WL_FONT_BOLD, WL_FONT_MONO, WL_FONT_GLYPH } WlFontKind;
typedef enum { WL_ALIGN_LEFT=0, WL_ALIGN_CENTER, WL_ALIGN_RIGHT } WlAlign;
typedef struct { uint32_t start, len; } WlUtf16Range;

size_t wl_char_indices_to_utf16_ranges(const char *utf8_text, const size_t *match_indices, size_t match_count, WlUtf16Range *out_ranges, size_t max_ranges);
void wl_icon_pixels_free(WlIconPixels *px);
#endif
