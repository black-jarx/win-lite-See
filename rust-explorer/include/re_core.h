#ifndef WL_RE_CORE_H
#define WL_RE_CORE_H

#include <stddef.h>
#include <stdint.h>

#define RE_MAX_ENTRIES 512
#define RE_MAX_NAME 256
#define RE_MAX_PATH 512
#define RE_MAX_TABS 16

typedef struct {
    char name[RE_MAX_NAME];
    int is_dir;
    uint64_t size_bytes;
} re_entry_t;

typedef struct {
    char path[RE_MAX_PATH];
    re_entry_t entries[RE_MAX_ENTRIES];
    size_t count;
    int selected_index;
    int show_hidden;
} re_tab_t;

typedef struct {
    re_tab_t tabs[RE_MAX_TABS];
    size_t tab_count;
    int active_tab;
} re_state_t;

void re_init(re_state_t *st, const char *initial_path);
int re_add_tab(re_state_t *st, const char *path);
int re_close_tab(re_state_t *st, int index);
void re_clear_entries(re_tab_t *tab);
int re_add_entry(re_tab_t *tab, const char *name, int is_dir, uint64_t size_bytes);
void re_sort_entries(re_tab_t *tab);
int re_navigate_up(re_tab_t *tab);
void re_format_size(uint64_t bytes, char *out, size_t cap);

#endif
