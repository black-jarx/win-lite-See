#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "wl_theme.h"
#include "wl_d2d.h"
#include "wl_guardian.h"
#include "wl_popup_menu.h"
#include "qs_core.h"
#include "re_core.h"
#include "tb_core.h"
#include "st_core.h"
#include "inst_core.h"

static void test_theme_and_d2d(void) {
    assert(strcmp(wl_preset_str(WL_PRESET_LIQUID_GLASS), "liquid_glass") == 0);
    assert(wl_preset_parse("tokyo_night") == WL_PRESET_TOKYO_NIGHT);
    assert(wl_backdrop_parse("MICA_ALT") == WL_BACKDROP_MICA_ALT);
    WlRgb c = wl_rgb_from_hex(0x0078D4u);
    assert(c.b == 0xD4u);
    assert(wl_rgb_luminance(c) > 0.0f);

    WlUtf16Range ranges[4];
    size_t n = wl_char_indices_to_utf16_ranges("hello", (const size_t[]){0, 1}, 2, ranges, 4);
    assert(n == 1 && ranges[0].start == 0 && ranges[0].len == 2);
}

static void test_guardian_and_menu(void) {
    WlMenuPalette pal = wl_menu_palette_from_preset(WL_PRESET_LIQUID_GLASS, WL_THEME_DARK, wl_rgb_from_hex(0x60CDFFu));
    assert(pal.bg_top.a > 0.0f);
    int32_t ox = 0, oy = 0;
    wl_compute_menu_rect(100, 100, 200, 150, WL_MENU_TOP_LEFT, 0, 0, 1920, 1040, &ox, &oy);
    assert(ox == 100 && oy == 100);
}

static void test_quicksearch(void) {
    qs_state_t qs;
    qs_init(&qs);
    qs_set_query(&qs, "Note");
    int idx[QS_MAX_ITEMS];
    size_t n = qs_filter_indices(&qs, idx, QS_MAX_ITEMS);
    assert(n >= 1);
    assert(strcmp(qs.items[idx[0]].title, "Notepad") == 0);
    assert(qs_record_launch(&qs, (size_t)idx[0]) == 0);
    assert(qs.items[idx[0]].launch_count == 1);
}

static void test_explorer(void) {
    re_state_t re;
    re_init(&re, "C:\\Users\\Demo");
    re_tab_t *tab = &re.tabs[re.active_tab];
    printf("4a tab=%p active=%d count=%zu\n", (void*)tab, re.active_tab, re.tab_count);
    assert(re_add_entry(tab, ".hidden", 0, 10) == 0);
    assert(tab->count == 0);
    assert(re_add_entry(tab, "readme.txt", 0, 2048) == 0);
    assert(re_add_entry(tab, "src", 1, 0) == 0);
    re_sort_entries(tab);
    assert(strcmp(tab->entries[0].name, "src") == 0);
    assert(re_navigate_up(tab) == 1);
    assert(strcmp(tab->path, "C:\\Users") == 0);
}

static void test_taskbar_settings_installer(void) {
    tb_state_t tb;
    tb_init(&tb, 44);
    printf("5a tb_init\n");
    assert(tb_upsert_task(&tb, 1001, "Editor", 1, 0) == 0);
    assert(tb.count == 1);
    char clk[16];
    tb_format_clock(9, 5, 1, 3, clk, sizeof(clk));
    assert(strcmp(clk, "09:05:03") == 0);
    printf("5b tb ok\n");

    st_config_t cfg;
    st_init(&cfg);
    printf("5c st_init\n");
    st_apply_preset(&cfg, "tokyo_night");
    printf("5d st_apply_preset\n");
    char ini[512];
    assert(st_serialize_ini(&cfg, ini, sizeof(ini)) == 0);
    printf("5e st_serialize_ini\n");
    st_config_t parsed;
    st_init(&parsed);
    assert(st_parse_ini(&parsed, ini) == 0);
    assert(parsed.preset == WL_PRESET_TOKYO_NIGHT);
    printf("5f st ok\n");

    const uint8_t payload[] = "bundle-data";
    inst_bundle_header_t hdr;
    assert(inst_build_bundle_header(&hdr, 2, payload, sizeof(payload) - 1) == 0);
    assert(inst_verify_bundle_header(&hdr, payload, sizeof(payload) - 1) == 1);
    assert(inst_verify_bundle_header(&hdr, payload, sizeof(payload)) == 0);
    printf("5. done\n");
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    printf("1. theme_and_d2d\n"); test_theme_and_d2d();
    printf("2. guardian_and_menu\n"); test_guardian_and_menu();
    printf("3. quicksearch\n"); test_quicksearch();
    printf("4. explorer\n"); test_explorer();
    printf("5. taskbar_settings_installer\n"); test_taskbar_settings_installer();
    printf("ALL WIN-LITE C UNIT TESTS PASSED\n");
    return 0;
}
