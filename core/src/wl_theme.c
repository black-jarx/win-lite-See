#ifdef _WIN32
#include <string.h>
#define strcasecmp _stricmp
#else
#include <strings.h>
#endif
#include "wl_theme.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dwmapi.h>
#else
#include <strings.h>
#ifndef MAX_PATH
#define MAX_PATH 260
#endif
#endif

const float WL_SQUIRCLE_N4[13][2] = {
    {0.00000f,1.00000f},{0.00203f,0.70000f},{0.01601f,0.50000f},{0.04485f,0.36000f},
    {0.08007f,0.27000f},{0.11968f,0.20500f},{0.15910f,0.15910f},{0.20500f,0.11968f},
    {0.27000f,0.08007f},{0.36000f,0.04485f},{0.50000f,0.01601f},{0.70000f,0.00203f},{1.00000f,0.00000f}
};
static bool g_custom_cached = false;
static WlCustomThemeConfig g_custom_cache;

WlRgb wl_rgb_from_hex(uint32_t hex) { return (WlRgb){(uint8_t)((hex>>16)&0xFFu),(uint8_t)((hex>>8)&0xFFu),(uint8_t)(hex&0xFFu)}; }
float wl_rgb_luminance(WlRgb c) { return 0.2126f*(c.r/255.0f)+0.7152f*(c.g/255.0f)+0.0722f*(c.b/255.0f); }
WlRgb wl_rgb_blend(WlRgb a, WlRgb b, float t) {
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    float inv = 1.0f - t;
    return (WlRgb){(uint8_t)(a.r*inv+b.r*t+0.5f),(uint8_t)(a.g*inv+b.g*t+0.5f),(uint8_t)(a.b*inv+b.b*t+0.5f)};
}
WlRgba wl_rgba(float r, float g, float b, float a) { return (WlRgba){r,g,b,a}; }
WlRgba wl_rgba_u8(uint8_t r, uint8_t g, uint8_t b, float a) { return wl_rgba(r/255.0f,g/255.0f,b/255.0f,a); }
WlRgba wl_rgba_from_rgb(WlRgb c, float a) { return wl_rgba_u8(c.r,c.g,c.b,a); }
WlRgba wl_rgba_hex(uint32_t rgb, float a) { return wl_rgba_u8((rgb>>16)&0xFFu,(rgb>>8)&0xFFu,rgb&0xFFu,a); }
WlRgba wl_rgba_with_alpha(WlRgba c, float a) { c.a = a; return c; }

const char *wl_backdrop_str(WlBackdropKind b) {
    switch (b) { case WL_BACKDROP_CLEAR_GLASS: return "clear_glass"; case WL_BACKDROP_ACRYLIC: return "acrylic"; case WL_BACKDROP_MICA: return "mica"; case WL_BACKDROP_MICA_ALT: return "mica_alt"; default: return "none"; }
}
WlBackdropKind wl_backdrop_parse(const char *s) {
    if (!s) return WL_BACKDROP_CLEAR_GLASS;
    if (strcasecmp(s,"acrylic")==0) return WL_BACKDROP_ACRYLIC;
    if (strcasecmp(s,"mica")==0) return WL_BACKDROP_MICA;
    if (strcasecmp(s,"mica_alt")==0||strcasecmp(s,"micaalt")==0) return WL_BACKDROP_MICA_ALT;
    if (strcasecmp(s,"none")==0||strcasecmp(s,"opaque")==0||strcasecmp(s,"solid")==0) return WL_BACKDROP_NONE;
    return WL_BACKDROP_CLEAR_GLASS;
}
const char *wl_backdrop_label(WlBackdropKind b) {
    switch (b) { case WL_BACKDROP_CLEAR_GLASS: return "Clear Glass"; case WL_BACKDROP_ACRYLIC: return "Acrylic"; case WL_BACKDROP_MICA: return "Mica"; case WL_BACKDROP_MICA_ALT: return "Mica Alt"; default: return "Opaque"; }
}
int32_t wl_backdrop_dwm_value(WlBackdropKind b) {
    return b==WL_BACKDROP_MICA?2:(b==WL_BACKDROP_ACRYLIC?3:(b==WL_BACKDROP_MICA_ALT?4:1));
}
const char *wl_preset_str(WlThemePreset p) {
    switch (p) {
        case WL_PRESET_ORIGINAL_MICA: return "original_mica"; case WL_PRESET_OLED_OBSIDIAN: return "oled_obsidian";
        case WL_PRESET_LINEAR_DARK: return "linear_dark"; case WL_PRESET_VISION_FROSTED: return "vision_frosted";
        case WL_PRESET_CATPPUCCIN_MOCHA: return "catppuccin_mocha"; case WL_PRESET_CATPPUCCIN_LATTE: return "catppuccin_latte";
        case WL_PRESET_TOKYO_NIGHT: return "tokyo_night"; case WL_PRESET_CUSTOM: return "custom"; default: return "liquid_glass";
    }
}
WlThemePreset wl_preset_parse(const char *s) {
    if (!s) return WL_PRESET_LIQUID_GLASS;
    for (int i = 0; i < WL_PRESET_COUNT; i++) if (strcmp(s, wl_preset_str((WlThemePreset)i)) == 0) return (WlThemePreset)i;
    return WL_PRESET_LIQUID_GLASS;
}
const char *wl_preset_label(WlThemePreset p) {
    switch (p) {
        case WL_PRESET_ORIGINAL_MICA: return "Original Mica"; case WL_PRESET_OLED_OBSIDIAN: return "OLED Obsidian";
        case WL_PRESET_LINEAR_DARK: return "Linear Dark"; case WL_PRESET_VISION_FROSTED: return "Vision Glass";
        case WL_PRESET_CATPPUCCIN_MOCHA: return "Catppuccin Mocha"; case WL_PRESET_CATPPUCCIN_LATTE: return "Catppuccin Latte";
        case WL_PRESET_TOKYO_NIGHT: return "Tokyo Night"; case WL_PRESET_CUSTOM: return "Custom"; default: return "Liquid Glass";
    }
}
WlCustomThemeConfig wl_custom_theme_default(void) {
    return (WlCustomThemeConfig){0x0E1320u,0x1A2236u,0x38BDF8u,false,45,WL_BACKDROP_CLEAR_GLASS,false,true};
}
uint32_t wl_custom_theme_derive_panel(uint32_t base_hex, bool light_mode) {
    WlRgb b = wl_rgb_blend(wl_rgb_from_hex(base_hex), light_mode?(WlRgb){20,28,43}:(WlRgb){255,255,255}, light_mode?0.08f:0.11f);
    return ((uint32_t)b.r<<16)|((uint32_t)b.g<<8)|(uint32_t)b.b;
}
float wl_custom_theme_opacity(const WlCustomThemeConfig *cfg) {
    if (!cfg || cfg->backdrop == WL_BACKDROP_NONE) return 1.0f;
    uint8_t p = cfg->opacity_pct;
    if (p<10) p=10;
    if (p>100) p=100;
    return (float)p / 100.0f;
}
WlThemeMeta wl_preset_meta(WlThemePreset p) {
    switch (p) {
        case WL_PRESET_ORIGINAL_MICA: return (WlThemeMeta){"original_mica","Original (Win11 Mica)","Classic Fluent Mica","Win11 Mica","Low","~46 MB",WL_BACKDROP_MICA,false,false,WL_THEME_DARK,0x181615u,0x2A2726u,0x0078D4u};
        case WL_PRESET_OLED_OBSIDIAN: return (WlThemeMeta){"oled_obsidian","OLED Obsidian","True #000000 black","Flat Opaque","Lowest","~44 MB",WL_BACKDROP_NONE,false,true,WL_THEME_DARK,0x000000u,0x111114u,0x38BDF8u};
        case WL_PRESET_LINEAR_DARK: return (WlThemeMeta){"linear_dark","Linear Dark","Charcoal slate","Flat Opaque","Lowest","~44 MB",WL_BACKDROP_NONE,false,true,WL_THEME_DARK,0x0D1017u,0x171B26u,0x6366F1u};
        case WL_PRESET_VISION_FROSTED: return (WlThemeMeta){"vision_frosted","Vision Frosted Glass","Frosted glass","Acrylic Glass","Moderate","~52 MB",WL_BACKDROP_ACRYLIC,true,false,WL_THEME_DARK,0x1D2433u,0x3A455Cu,0x60A5FAu};
        case WL_PRESET_CATPPUCCIN_MOCHA: return (WlThemeMeta){"catppuccin_mocha","Catppuccin Mocha","Mocha dark","Mica Alt","Low","~46 MB",WL_BACKDROP_MICA_ALT,false,true,WL_THEME_DARK,0x1E1E2Eu,0x313244u,0xCBA6F7u};
        case WL_PRESET_CATPPUCCIN_LATTE: return (WlThemeMeta){"catppuccin_latte","Catppuccin Latte","Latte light","Win11 Mica","Low","~46 MB",WL_BACKDROP_MICA,false,true,WL_THEME_LIGHT,0xEFF1F5u,0xCCD0DAu,0x8839EFu};
        case WL_PRESET_TOKYO_NIGHT: return (WlThemeMeta){"tokyo_night","Tokyo Night","Tokyo night","Mica Alt","Low","~46 MB",WL_BACKDROP_MICA_ALT,false,true,WL_THEME_DARK,0x1A1B26u,0x24283Bu,0x7AA2F7u};
        case WL_PRESET_CUSTOM: {
            WlCustomThemeConfig c = wl_cached_custom_theme();
            return (WlThemeMeta){"custom","Custom Theme","Custom config",wl_backdrop_label(c.backdrop),"Low","~46 MB",c.backdrop,c.use_squircles,true,c.light_mode?WL_THEME_LIGHT:WL_THEME_DARK,c.base_hex,c.panel_hex,c.accent_hex};
        }
        default: return (WlThemeMeta){"liquid_glass","Adaptive Liquid Glass","Zero-blur glass","Clear Glass","Lowest","~44 MB",WL_BACKDROP_CLEAR_GLASS,true,false,WL_THEME_DARK,0x0E1118u,0x22293Au,0x3B9EFFu};
    }
}
static bool build_winlite_path(const char *leaf, char *out, size_t cap) {
    const char *local = getenv("LOCALAPPDATA");
    if (!local || !*local) return false;
    return snprintf(out, cap, "%s\\WinLite\\%s", local, leaf) > 0;
}
bool wl_load_shared_theme_from_path(const char *path, WlThemePreset *out) {
    if (!path || !out) return false;
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    char buf[512]={0}; size_t n = fread(buf,1,sizeof(buf)-1,f); fclose(f); buf[n]='\0';
    char *p = strstr(buf,"\"theme\"");
    if (!p) return false;
    p = strchr(p+7,':');
    if (!p) return false;
    p = strchr(p+1,'"');
    if (!p) return false;
    p++;
    char *e = strchr(p,'"');
    if (!e) return false;
    *e='\0';
    *out = wl_preset_parse(p); return true;
}
bool wl_save_shared_theme_to_path(const char *path, WlThemePreset preset) {
    if (!path) return false;
    FILE *f = fopen(path, "wb");
    if (!f) return false;
    fprintf(f, "{\n  \"theme\": \"%s\"\n}\n", wl_preset_str(preset)); fclose(f); return true;
}
WlThemePreset wl_load_shared_theme_preset(void) {
    wl_reload_custom_theme();
    char path[MAX_PATH]; WlThemePreset p = WL_PRESET_LIQUID_GLASS;
    if (build_winlite_path("theme.json", path, sizeof(path)) && wl_load_shared_theme_from_path(path, &p)) return p;
    return WL_PRESET_LIQUID_GLASS;
}
void wl_save_shared_theme_preset(WlThemePreset preset) {
    char path[MAX_PATH];
    if (build_winlite_path("theme.json", path, sizeof(path))) wl_save_shared_theme_to_path(path, preset);
}
WlCustomThemeConfig wl_reload_custom_theme(void) {
    WlCustomThemeConfig cfg = wl_custom_theme_default();
    g_custom_cache = cfg; g_custom_cached = true; return cfg;
}
WlCustomThemeConfig wl_cached_custom_theme(void) { return g_custom_cached ? g_custom_cache : wl_reload_custom_theme(); }
void wl_save_custom_theme(const WlCustomThemeConfig *cfg) { if (cfg) { g_custom_cache = *cfg; g_custom_cached = true; } }
WlThemeMode wl_parse_apps_use_light_theme(bool has_val, uint32_t val) { return (has_val && val != 0) ? WL_THEME_LIGHT : WL_THEME_DARK; }
WlRgb wl_parse_colorization_argb(uint32_t argb) { return (WlRgb){(uint8_t)((argb>>16)&0xFFu),(uint8_t)((argb>>8)&0xFFu),(uint8_t)(argb&0xFFu)}; }
void wl_derive_accent_colors(WlRgb base, WlThemeMode mode, WlRgb *p, WlRgb *d) {
    float lum = wl_rgb_luminance(base);
    WlRgb pr = base, dp = base;
    if (mode == WL_THEME_DARK) {
        if (lum < 0.48f) pr = wl_rgb_blend(base, (WlRgb){255,255,255}, 0.35f);
        if (lum > 0.65f) dp = wl_rgb_blend(base, (WlRgb){0,0,0}, 0.30f);
    } else {
        if (lum > 0.42f) pr = wl_rgb_blend(base, (WlRgb){0,0,0}, 0.30f);
        dp = wl_rgb_blend(pr, (WlRgb){0,0,0}, 0.16f);
    }
    if (p) *p = pr;
    if (d) *d = dp;
}
bool wl_is_theme_setting_change(const char *s) {
    return !s || !*s || strcasecmp(s,"ImmersiveColorSet")==0 || strcasecmp(s,"WindowsThemeElement")==0;
}
WlDwmThemeColors wl_dwm_colors(WlThemeMode mode) {
    return mode==WL_THEME_DARK ? (WlDwmThemeColors){1,0x00403C3Au,0xFFFFFFFFu} : (WlDwmThemeColors){0,0x00D4D0CCu,0xFFFFFFFFu};
}
WlDwmWindowConfig wl_dwm_window_config(WlThemePreset preset, WlThemeMode sys_mode) {
    WlThemeMeta m = wl_preset_meta(preset);
    WlThemeMode eff = m.has_forced_mode ? m.forced_mode : sys_mode;
    return (WlDwmWindowConfig){wl_dwm_colors(eff), m.backdrop, eff==WL_THEME_DARK?0x381E1814u:0x48FCF7F4u};
}
#ifdef _WIN32
void wl_win_apply_native_menu_theme(WlThemeMode mode) { (void)mode; }
WlThemeMode wl_win_read_system_theme_mode(void) { return WL_THEME_DARK; }
WlRgb wl_win_read_dwm_accent_color(void) { return wl_rgb_from_hex(DEFAULT_ACCENT_HEX); }
WlThemeMode wl_win_init_native_menu_theme(void) { return WL_THEME_DARK; }
void wl_win_broadcast_theme_changed(void) {}
void wl_win_broadcast_config_changed(void) {}
#endif
