#include "wl_popup_menu.h"
WlMenuPalette wl_menu_palette_from_preset(WlThemePreset p, WlThemeMode sys, WlRgb acc) {
    WlThemeMeta m = wl_preset_meta(p);
    WlThemeMode eff = m.has_forced_mode ? m.forced_mode : sys;
    WlRgb pr, dp; wl_derive_accent_colors(acc, eff, &pr, &dp);
    return eff == WL_THEME_LIGHT
        ? (WlMenuPalette){wl_rgba_hex(0xFFFFFFu,0.62f),wl_rgba_hex(0xEDF2FAu,0.72f),wl_rgba_hex(0x141C2Bu,0.96f),wl_rgba_from_rgb(pr,1.0f)}
        : (WlMenuPalette){wl_rgba_hex(0x101624u,0.48f),wl_rgba_hex(0x090D16u,0.58f),wl_rgba_u8(246,249,255,0.98f),wl_rgba_from_rgb(pr,1.0f)};
}
void wl_compute_menu_rect(int32_t ax, int32_t ay, int32_t w, int32_t h, WlMenuAlign align, int32_t wl, int32_t wt, int32_t wr, int32_t wb, int32_t *ox, int32_t *oy) {
    int32_t x = (align==WL_MENU_TOP_RIGHT||align==WL_MENU_BOTTOM_RIGHT)?(ax-w):ax;
    int32_t y = (align==WL_MENU_BOTTOM_LEFT||align==WL_MENU_BOTTOM_RIGHT)?(ay-h):ay;
    int32_t pad = 6;
    if (x < wl + pad) x = wl + pad;
    if (x > wr - w - pad) x = wr - w - pad;
    if (y < wt + pad) y = wt + pad;
    if (y > wb - h - pad) y = wb - h - pad;
    if (ox) *ox = x;
    if (oy) *oy = y;
}
