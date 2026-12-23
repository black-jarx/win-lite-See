#include "tb_core.h"
#include <stdio.h>
#include <string.h>

void tb_init(tb_state_t *st, int height_px) {
    if (!st) return;
    memset(st, 0, sizeof(*st));
    st->height_px = (height_px > 0) ? height_px : 44;
    st->show_clock = 1;
}

int tb_upsert_task(tb_state_t *st, uint64_t hwnd_id, const char *title, int active, int minimized) {
    if (!st) return -1;
    for (size_t i = 0; i < st->count; i++) {
        if (st->tasks[i].hwnd_id == hwnd_id) {
            snprintf(st->tasks[i].title, sizeof(st->tasks[i].title), "%s", title ? title : "");
            st->tasks[i].active = active ? 1 : 0;
            st->tasks[i].minimized = minimized ? 1 : 0;
            return 0;
        }
    }
    if (st->count >= TB_MAX_TASKS) return -1;
    tb_task_t *t = &st->tasks[st->count++];
    t->hwnd_id = hwnd_id;
    snprintf(t->title, sizeof(t->title), "%s", title ? title : "");
    t->active = active ? 1 : 0;
    t->minimized = minimized ? 1 : 0;
    return 0;
}

int tb_remove_task(tb_state_t *st, uint64_t hwnd_id) {
    if (!st) return -1;
    for (size_t i = 0; i < st->count; i++) {
        if (st->tasks[i].hwnd_id == hwnd_id) {
            for (size_t j = i; j + 1 < st->count; j++) st->tasks[j] = st->tasks[j + 1];
            st->count--;
            return 0;
        }
    }
    return -1;
}

void tb_format_clock(int hour, int minute, int show_seconds, int second, char *out, size_t cap) {
    if (!out || cap == 0) return;
    if (show_seconds) snprintf(out, cap, "%02d:%02d:%02d", hour % 24, minute % 60, second % 60);
    else snprintf(out, cap, "%02d:%02d", hour % 24, minute % 60);
}
