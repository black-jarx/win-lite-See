#ifndef WL_POPUP_MENU_H
#define WL_POPUP_MENU_H
#include "wl_theme.h"
#include <stdint.h>
typedef enum { WL_MENU_TOP_LEFT=0, WL_MENU_TOP_RIGHT, WL_MENU_BOTTOM_LEFT, WL_MENU_BOTTOM_RIGHT } WlMenuAlign;
typedef struct { WlRgba bg_top, bg_bot, text, accent; } WlMenuPalette;
WlMenuPalette wl_menu_palette_from_preset(WlThemePreset preset, WlThemeMode system_mode, WlRgb base_accent);
void wl_compute_menu_rect(int32_t ax, int32_t ay, int32_t w, int32_t h, WlMenuAlign align, int32_t wl, int32_t wt, int32_t wr, int32_t wb, int32_t *ox, int32_t *oy);
#endif
