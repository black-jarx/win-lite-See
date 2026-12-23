#ifndef WL_THEME_H
#define WL_THEME_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define WINLITE_THEME_BROADCAST_MSG  "WinLiteThemeChanged"
#define WINLITE_CONFIG_BROADCAST_MSG "WinLiteConfigChanged"
#define DEFAULT_ACCENT_HEX           0x0078D4u
#define WIN11_CYAN_HEX               0x60CDFFu

typedef enum { WL_THEME_DARK = 0, WL_THEME_LIGHT = 1 } WlThemeMode;
typedef enum { WL_BACKDROP_NONE = 0, WL_BACKDROP_CLEAR_GLASS = 1, WL_BACKDROP_MICA = 2, WL_BACKDROP_MICA_ALT = 3, WL_BACKDROP_ACRYLIC = 4 } WlBackdropKind;
typedef enum {
    WL_PRESET_LIQUID_GLASS = 0, WL_PRESET_ORIGINAL_MICA, WL_PRESET_OLED_OBSIDIAN,
    WL_PRESET_LINEAR_DARK, WL_PRESET_VISION_FROSTED, WL_PRESET_CATPPUCCIN_MOCHA,
    WL_PRESET_CATPPUCCIN_LATTE, WL_PRESET_TOKYO_NIGHT, WL_PRESET_CUSTOM, WL_PRESET_COUNT
} WlThemePreset;

typedef struct { uint8_t r, g, b; } WlRgb;
typedef struct { float r, g, b, a; } WlRgba;
typedef struct { int32_t immersive_dark; uint32_t border_colorref, caption_colorref; } WlDwmThemeColors;
typedef struct { WlDwmThemeColors colors; WlBackdropKind backdrop; uint32_t acrylic_fallback_abgr; } WlDwmWindowConfig;
typedef struct {
    uint32_t base_hex, panel_hex, accent_hex;
    bool use_system_accent;
    uint8_t opacity_pct;
    WlBackdropKind backdrop;
    bool light_mode, use_squircles;
} WlCustomThemeConfig;
typedef struct {
    const char *id, *name, *subtitle, *material_label, *ram_tier, *ram_estimate;
    WlBackdropKind backdrop; bool use_squircles, has_forced_mode; WlThemeMode forced_mode;
    uint32_t swatch_bg, swatch_panel, swatch_accent;
} WlThemeMeta;

extern const float WL_SQUIRCLE_N4[13][2];

WlRgb wl_rgb_from_hex(uint32_t hex);
float wl_rgb_luminance(WlRgb c);
WlRgb wl_rgb_blend(WlRgb a, WlRgb b, float t);
WlRgba wl_rgba(float r, float g, float b, float a);
WlRgba wl_rgba_u8(uint8_t r, uint8_t g, uint8_t b, float a);
WlRgba wl_rgba_from_rgb(WlRgb c, float a);
WlRgba wl_rgba_hex(uint32_t rgb, float a);
WlRgba wl_rgba_with_alpha(WlRgba c, float a);
const char *wl_backdrop_str(WlBackdropKind b);
WlBackdropKind wl_backdrop_parse(const char *s);
const char *wl_backdrop_label(WlBackdropKind b);
int32_t wl_backdrop_dwm_value(WlBackdropKind b);
const char *wl_preset_str(WlThemePreset p);
WlThemePreset wl_preset_parse(const char *s);
const char *wl_preset_label(WlThemePreset p);
WlThemeMeta wl_preset_meta(WlThemePreset p);
WlCustomThemeConfig wl_custom_theme_default(void);
uint32_t wl_custom_theme_derive_panel(uint32_t base_hex, bool light_mode);
float wl_custom_theme_opacity(const WlCustomThemeConfig *cfg);
WlCustomThemeConfig wl_cached_custom_theme(void);
WlCustomThemeConfig wl_reload_custom_theme(void);
void wl_save_custom_theme(const WlCustomThemeConfig *cfg);
bool wl_load_shared_theme_from_path(const char *path, WlThemePreset *out);
bool wl_save_shared_theme_to_path(const char *path, WlThemePreset preset);
WlThemePreset wl_load_shared_theme_preset(void);
void wl_save_shared_theme_preset(WlThemePreset preset);
WlThemeMode wl_parse_apps_use_light_theme(bool has_val, uint32_t val);
WlRgb wl_parse_colorization_argb(uint32_t argb);
void wl_derive_accent_colors(WlRgb base, WlThemeMode mode, WlRgb *out_primary, WlRgb *out_deep);
bool wl_is_theme_setting_change(const char *section);
WlDwmThemeColors wl_dwm_colors(WlThemeMode mode);
WlDwmWindowConfig wl_dwm_window_config(WlThemePreset preset, WlThemeMode system_mode);

#ifdef _WIN32
void wl_win_apply_native_menu_theme(WlThemeMode mode);
WlThemeMode wl_win_read_system_theme_mode(void);
WlRgb wl_win_read_dwm_accent_color(void);
WlThemeMode wl_win_init_native_menu_theme(void);
void wl_win_broadcast_theme_changed(void);
void wl_win_broadcast_config_changed(void);
#endif
#endif
