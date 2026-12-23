#include "re_core.h"
#include <stdio.h>
#include <string.h>

static void copy_str(char *dst, size_t cap, const char *src) {
    if (!dst || cap == 0) return;
    if (!src) { dst[0] = '\0'; return; }
    snprintf(dst, cap, "%s", src);
}

void re_init(re_state_t *st, const char *initial_path) {
    if (!st) return;
    memset(st, 0, sizeof(*st));
    re_add_tab(st, initial_path ? initial_path : "C:\\");
}

int re_add_tab(re_state_t *st, const char *path) {
    if (!st || st->tab_count >= RE_MAX_TABS) return -1;
    re_tab_t *t = &st->tabs[st->tab_count];
    memset(t, 0, sizeof(*t));
    copy_str(t->path, sizeof(t->path), path ? path : "C:\\");
    st->active_tab = (int)st->tab_count;
    st->tab_count++;
    return st->active_tab;
}

int re_close_tab(re_state_t *st, int index) {
    if (!st || st->tab_count <= 1 || index < 0 || (size_t)index >= st->tab_count) return -1;
    for (size_t i = (size_t)index; i + 1 < st->tab_count; i++) {
        st->tabs[i] = st->tabs[i + 1];
    }
    st->tab_count--;
    if (st->active_tab >= (int)st->tab_count) {
        st->active_tab = (int)st->tab_count - 1;
    }
    return 0;
}

void re_clear_entries(re_tab_t *tab) {
    if (!tab) return;
    tab->count = 0;
    tab->selected_index = 0;
}

int re_add_entry(re_tab_t *tab, const char *name, int is_dir, uint64_t size_bytes) {
    if (!tab || !name || tab->count >= RE_MAX_ENTRIES) return -1;
    if (!tab->show_hidden && name[0] == '.') return 0;
    re_entry_t *e = &tab->entries[tab->count++];
    copy_str(e->name, sizeof(e->name), name);
    e->is_dir = is_dir ? 1 : 0;
    e->size_bytes = size_bytes;
    return 0;
}

void re_sort_entries(re_tab_t *tab) {
    if (!tab || tab->count < 2) return;
    for (size_t i = 0; i < tab->count; i++) {
        for (size_t j = i + 1; j < tab->count; j++) {
            re_entry_t *a = &tab->entries[i];
            re_entry_t *b = &tab->entries[j];
            int swap = 0;
            if (a->is_dir != b->is_dir) swap = (b->is_dir > a->is_dir);
            else swap = (strcmp(a->name, b->name) > 0);
            if (swap) {
                re_entry_t tmp = *a;
                *a = *b;
                *b = tmp;
            }
        }
    }
}

int re_navigate_up(re_tab_t *tab) {
    if (!tab) return -1;
    size_t len = strlen(tab->path);
    if (len <= 3) return 0;
    while (len > 3 && (tab->path[len - 1] == '\\' || tab->path[len - 1] == '/')) len--;
    while (len > 3 && tab->path[len - 1] != '\\' && tab->path[len - 1] != '/') len--;
    if (len <= 3) {
        tab->path[3] = '\0';
    } else {
        tab->path[len - 1] = '\0';
    }
    re_clear_entries(tab);
    return 1;
}

void re_format_size(uint64_t bytes, char *out, size_t cap) {
    if (!out || cap == 0) return;
    const char *units[] = {"B", "KB", "MB", "GB", "TB"};
    double val = (double)bytes;
    int u = 0;
    while (val >= 1024.0 && u < 4) { val /= 1024.0; u++; }
    if (u == 0) snprintf(out, cap, "%llu %s", (unsigned long long)bytes, units[u]);
    else snprintf(out, cap, "%.1f %s", val, units[u]);
}
