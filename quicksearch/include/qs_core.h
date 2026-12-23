#ifndef WL_QS_CORE_H
#define WL_QS_CORE_H

#include <stddef.h>
#include <stdint.h>

#define QS_MAX_ITEMS 256
#define QS_MAX_QUERY 256
#define QS_MAX_TITLE 128
#define QS_MAX_PATH 512

typedef enum {
    QS_KIND_APP = 0,
    QS_KIND_FILE = 1,
    QS_KIND_SETTING = 2,
    QS_KIND_COMMAND = 3
} qs_item_kind_t;

typedef struct {
    char title[QS_MAX_TITLE];
    char subtitle[QS_MAX_PATH];
    char target[QS_MAX_PATH];
    qs_item_kind_t kind;
    int score;
    uint32_t launch_count;
} qs_item_t;

typedef struct {
    qs_item_t items[QS_MAX_ITEMS];
    size_t count;
    char query[QS_MAX_QUERY];
    int selected_index;
} qs_state_t;

void qs_init(qs_state_t *st);
int qs_add_item(qs_state_t *st, const char *title, const char *subtitle, const char *target, qs_item_kind_t kind);
int qs_fuzzy_score(const char *haystack, const char *needle, int *out_score);
void qs_set_query(qs_state_t *st, const char *query);
size_t qs_filter_indices(const qs_state_t *st, int *out_indices, size_t max_indices);
void qs_move_selection(qs_state_t *st, int delta, size_t visible_count);
int qs_record_launch(qs_state_t *st, size_t item_index);

#endif
