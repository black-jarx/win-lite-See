#ifndef WL_ST_CORE_H
#define WL_ST_CORE_H

#include "wl_theme.h"

typedef enum {
    ST_TAB_APPEARANCE = 0,
    ST_TAB_EXPLORER = 1,
    ST_TAB_TASKBAR = 2,
    ST_TAB_SEARCH = 3,
    ST_TAB_ABOUT = 4
} st_tab_t;

typedef struct {
    st_tab_t active_tab;
    WlThemePreset preset;
    WlCustomThemeConfig custom_theme;
    int explorer_replace_shell;
    int taskbar_auto_hide;
    int search_hotkey_enabled;
    int dirty;
} st_config_t;

void st_init(st_config_t *cfg);
void st_apply_preset(st_config_t *cfg, const char *preset_name);
int st_serialize_ini(const st_config_t *cfg, char *out, size_t cap);
int st_parse_ini(st_config_t *cfg, const char *ini_text);

#endif
