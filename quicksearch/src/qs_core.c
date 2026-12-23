#include "qs_core.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

static void copy_str(char *dst, size_t cap, const char *src) {
    if (!dst || cap == 0) return;
    if (!src) { dst[0] = '\0'; return; }
    snprintf(dst, cap, "%s", src);
}

void qs_init(qs_state_t *st) {
    if (!st) return;
    memset(st, 0, sizeof(*st));
    qs_add_item(st, "Notepad", "System Editor", "notepad.exe", QS_KIND_APP);
    qs_add_item(st, "Calculator", "Math & Conversions", "calc.exe", QS_KIND_APP);
    qs_add_item(st, "Win-Lite Settings", "Shell & Theme Configuration", "win-lite-settings.exe", QS_KIND_SETTING);
    qs_add_item(st, "Win-Lite Explorer", "File Manager", "rust-explorer.exe", QS_KIND_APP);
    qs_add_item(st, "Lock Session", "Lock workstation", "rundll32.exe user32.dll,LockWorkStation", QS_KIND_COMMAND);
}

int qs_add_item(qs_state_t *st, const char *title, const char *subtitle, const char *target, qs_item_kind_t kind) {
    if (!st || st->count >= QS_MAX_ITEMS || !title) return -1;
    qs_item_t *it = &st->items[st->count++];
    memset(it, 0, sizeof(*it));
    copy_str(it->title, sizeof(it->title), title);
    copy_str(it->subtitle, sizeof(it->subtitle), subtitle ? subtitle : "");
    copy_str(it->target, sizeof(it->target), target ? target : "");
    it->kind = kind;
    return 0;
}

int qs_fuzzy_score(const char *haystack, const char *needle, int *out_score) {
    if (!haystack || !needle) return 0;
    if (needle[0] == '\0') {
        if (out_score) *out_score = 100;
        return 1;
    }
    const char *h = haystack;
    const char *n = needle;
    int score = 0;
    int consecutive = 0;
    int first_bonus = 1;

    while (*h && *n) {
        char hc = (char)tolower((unsigned char)*h);
        char nc = (char)tolower((unsigned char)*n);
        if (hc == nc) {
            score += 10 + consecutive * 5;
            if (first_bonus) { score += 15; first_bonus = 0; }
            consecutive++;
            n++;
        } else {
            consecutive = 0;
            score -= 1;
        }
        h++;
    }
    if (*n != '\0') return 0;
    if (out_score) *out_score = score;
    return 1;
}

void qs_set_query(qs_state_t *st, const char *query) {
    if (!st) return;
    copy_str(st->query, sizeof(st->query), query ? query : "");
    st->selected_index = 0;
}

size_t qs_filter_indices(const qs_state_t *st, int *out_indices, size_t max_indices) {
    if (!st || !out_indices || max_indices == 0) return 0;
    size_t n = 0;
    int scores[QS_MAX_ITEMS];
    for (size_t i = 0; i < st->count && n < max_indices; i++) {
        int s = 0;
        if (qs_fuzzy_score(st->items[i].title, st->query, &s) ||
            qs_fuzzy_score(st->items[i].subtitle, st->query, &s)) {
            out_indices[n] = (int)i;
            scores[n] = s + (int)(st->items[i].launch_count * 3);
            n++;
        }
    }
    for (size_t i = 0; i < n; i++) {
        for (size_t j = i + 1; j < n; j++) {
            if (scores[j] > scores[i]) {
                int ts = scores[i]; scores[i] = scores[j]; scores[j] = ts;
                int ti = out_indices[i]; out_indices[i] = out_indices[j]; out_indices[j] = ti;
            }
        }
    }
    return n;
}

void qs_move_selection(qs_state_t *st, int delta, size_t visible_count) {
    if (!st || visible_count == 0) {
        if (st) st->selected_index = 0;
        return;
    }
    int v = (int)visible_count;
    int next = (st->selected_index + delta) % v;
    if (next < 0) next += v;
    st->selected_index = next;
}

int qs_record_launch(qs_state_t *st, size_t item_index) {
    if (!st || item_index >= st->count) return -1;
    st->items[item_index].launch_count++;
    return 0;
}
