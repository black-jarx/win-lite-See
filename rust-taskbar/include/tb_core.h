#ifndef WL_TB_CORE_H
#define WL_TB_CORE_H

#include <stddef.h>
#include <stdint.h>

#define TB_MAX_TASKS 64
#define TB_MAX_TITLE 128

typedef struct {
    uint64_t hwnd_id;
    char title[TB_MAX_TITLE];
    int active;
    int minimized;
} tb_task_t;

typedef struct {
    tb_task_t tasks[TB_MAX_TASKS];
    size_t count;
    int height_px;
    int auto_hide;
    int show_clock;
} tb_state_t;

void tb_init(tb_state_t *st, int height_px);
int tb_upsert_task(tb_state_t *st, uint64_t hwnd_id, const char *title, int active, int minimized);
int tb_remove_task(tb_state_t *st, uint64_t hwnd_id);
void tb_format_clock(int hour, int minute, int show_seconds, int second, char *out, size_t cap);

#endif
