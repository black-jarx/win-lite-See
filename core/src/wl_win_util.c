#include "wl_win_util.h"
const char *wl_target_arch_label(void) {
#if defined(_M_X64) || defined(__x86_64__)
    return "x64";
#elif defined(_M_IX86) || defined(__i386__)
    return "x86";
#elif defined(_M_ARM64) || defined(__aarch64__)
    return "arm64";
#else
    return "unknown";
#endif
}
bool wl_is_windows_11_build(uint32_t build) { return build >= 22000u; }
uint32_t wl_default_acrylic_fallback_abgr(WlThemeMode mode, WlBackdropKind b) {
    if (mode == WL_THEME_DARK) {
        if (b == WL_BACKDROP_ACRYLIC) return 0xB8181412u;
        if (b == WL_BACKDROP_MICA || b == WL_BACKDROP_MICA_ALT) return 0xD8201D1Au;
    } else {
        if (b == WL_BACKDROP_ACRYLIC) return 0xC8F6F4F2u;
        if (b == WL_BACKDROP_MICA || b == WL_BACKDROP_MICA_ALT) return 0xE4F6F3F0u;
    }
    return 0u;
}
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dwmapi.h>
#include <psapi.h>
void wl_get_memory_usage_mb(double *ws, double *priv) {
    PROCESS_MEMORY_COUNTERS pmc; ZeroMemory(&pmc, sizeof(pmc)); pmc.cb = sizeof(pmc);
    if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        if (ws) *ws = (double)pmc.WorkingSetSize / (1024.0 * 1024.0);
        if (priv) *priv = (double)pmc.PagefileUsage / (1024.0 * 1024.0);
    }
}
void wl_apply_acrylic_glass(void *hwnd_ptr, WlThemeMode mode, WlBackdropKind b, uint32_t border) {
    HWND hwnd = (HWND)hwnd_ptr;
    MARGINS m = (b == WL_BACKDROP_NONE) ? (MARGINS){0,0,0,0} : (MARGINS){-1,-1,-1,-1};
    DwmExtendFrameIntoClientArea(hwnd, &m);
    BOOL dark = mode == WL_THEME_DARK ? TRUE : FALSE;
    DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
    int32_t bv = wl_backdrop_dwm_value(b);
    DwmSetWindowAttribute(hwnd, 38, &bv, sizeof(bv));
    DWORD brd = (b == WL_BACKDROP_NONE) ? border : 0xFFFFFFFEu;
    DwmSetWindowAttribute(hwnd, 34, &brd, sizeof(brd));
}
void *wl_acquire_single_instance(const wchar_t *name) {
    if (!name) return NULL;
    HANDLE h = CreateMutexW(NULL, TRUE, name);
    if (!h) return NULL;
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(h);
        return NULL;
    }
    return (void *)h;
}
void wl_enable_dark_titlebar(void *hwnd_ptr, int enable) {
    if (!hwnd_ptr) return;
    BOOL val = enable ? TRUE : FALSE;
    DwmSetWindowAttribute((HWND)hwnd_ptr, 20, &val, sizeof(val));
}
void wl_apply_rounded_corners(void *hwnd_ptr, int corner_pref) {
    if (!hwnd_ptr) return;
    int pref = corner_pref;
    DwmSetWindowAttribute((HWND)hwnd_ptr, 33, &pref, sizeof(pref));
}
#endif
