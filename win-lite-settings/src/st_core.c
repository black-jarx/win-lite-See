#include "st_core.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void st_init(st_config_t *cfg) {
    if (!cfg) return;
    memset(cfg, 0, sizeof(*cfg));
    cfg->preset = WL_PRESET_LIQUID_GLASS;
    cfg->custom_theme = wl_custom_theme_default();
    cfg->search_hotkey_enabled = 1;
}

void st_apply_preset(st_config_t *cfg, const char *preset_name) {
    if (!cfg || !preset_name) return;
    cfg->preset = wl_preset_parse(preset_name);
    WlThemeMeta meta = wl_preset_meta(cfg->preset);
    cfg->custom_theme.base_hex = meta.swatch_bg;
    cfg->custom_theme.panel_hex = meta.swatch_panel;
    cfg->custom_theme.accent_hex = meta.swatch_accent;
    cfg->custom_theme.backdrop = meta.backdrop;
    cfg->custom_theme.use_squircles = meta.use_squircles;
    cfg->dirty = 1;
}

int st_serialize_ini(const st_config_t *cfg, char *out, size_t cap) {
    if (!cfg || !out || cap == 0) return -1;
    WlRgb acc = wl_rgb_from_hex(cfg->custom_theme.accent_hex);
    int n = snprintf(out, cap,
        "[win-lite]\n"
        "preset=%s\n"
        "accent=#%02X%02X%02X\n"
        "explorer_replace_shell=%d\n"
        "taskbar_auto_hide=%d\n"
        "search_hotkey_enabled=%d\n",
        wl_preset_str(cfg->preset),
        acc.r, acc.g, acc.b,
        cfg->explorer_replace_shell,
        cfg->taskbar_auto_hide,
        cfg->search_hotkey_enabled);
    return (n > 0 && (size_t)n < cap) ? 0 : -1;
}

int st_parse_ini(st_config_t *cfg, const char *ini_text) {
    if (!cfg || !ini_text) return -1;
    const char *p = ini_text;
    while (*p) {
        const char *eol = strchr(p, '\n');
        size_t len = eol ? (size_t)(eol - p) : strlen(p);
        char line[256];
        if (len >= sizeof(line)) len = sizeof(line) - 1;
        memcpy(line, p, len);
        line[len] = '\0';
        size_t l = strlen(line);
        if (l > 0 && line[l - 1] == '\r') line[l - 1] = '\0';
        if (strncmp(line, "preset=", 7) == 0) {
            st_apply_preset(cfg, line + 7);
        } else if (strncmp(line, "explorer_replace_shell=", 23) == 0) {
            cfg->explorer_replace_shell = atoi(line + 23) ? 1 : 0;
        } else if (strncmp(line, "taskbar_auto_hide=", 18) == 0) {
            cfg->taskbar_auto_hide = atoi(line + 18) ? 1 : 0;
        } else if (strncmp(line, "search_hotkey_enabled=", 22) == 0) {
            cfg->search_hotkey_enabled = atoi(line + 22) ? 1 : 0;
        }
        if (!eol) break;
        p = eol + 1;
    }
    return 0;
}
