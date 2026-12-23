#ifndef WL_WIN_UTIL_H
#define WL_WIN_UTIL_H
#include "wl_theme.h"
#include "wl_d2d.h"
#include <stdbool.h>
#include <stdint.h>

typedef struct { uint32_t load_pct; double used_gb, total_gb; } WlMemoryStatus;
typedef enum { WL_SHAPE_NATIVE_ROUNDED=0, WL_SHAPE_SPOTLIGHT_PILL, WL_SHAPE_SPOTLIGHT_EXPANDED } WlWindowShape;

const char *wl_target_arch_label(void);
bool wl_is_windows_11_build(uint32_t build);
uint32_t wl_default_acrylic_fallback_abgr(WlThemeMode mode, WlBackdropKind backdrop);
#ifdef _WIN32
void wl_get_memory_usage_mb(double *ws, double *priv);
void wl_apply_acrylic_glass(void *hwnd, WlThemeMode mode, WlBackdropKind backdrop, uint32_t border_colorref);
#ifdef _WIN32
void *wl_acquire_single_instance(const wchar_t *name);
void wl_enable_dark_titlebar(void *hwnd, int enable);
void wl_apply_rounded_corners(void *hwnd, int corner_pref);
#endif
#endif
#ifdef _WIN32
void *wl_acquire_single_instance(const wchar_t *name);
void wl_enable_dark_titlebar(void *hwnd, int enable);
void wl_apply_rounded_corners(void *hwnd, int corner_pref);
#endif
#endif
