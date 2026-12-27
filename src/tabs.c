#include <stdio.h>
#include <string.h>
#include "lebui.h"
#include "internal.h"

static const char **g_tabbar_tabs = (const char **)0;
static int g_tabbar_count = 0;
static int g_tabbar_active = 0;

void lebui_tabbar_attach(const char **tabs, int count, int active, int cols) {
    (void)cols;
    if (!tabs || count <= 0) {
        lebui_tabbar_detach();
        return;
    }
    g_tabbar_tabs = tabs;
    g_tabbar_count = count;
    if (active < 0) active = 0;
    if (active >= count) active = count - 1;
    g_tabbar_active = active;
}

void lebui_tabbar_detach(void) {
    g_tabbar_tabs = (const char **)0;
    g_tabbar_count = 0;
}

int lebui_internal_top_content_row(void) {
    return (g_tabbar_tabs && g_tabbar_count > 0) ? 2 : 1;
}

void lebui_draw_titlebar(const char *title, int cols) {
    int len;

    if (g_tabbar_tabs && g_tabbar_count > 0) {
        lebui_draw_tabbar(g_tabbar_tabs, g_tabbar_count, g_tabbar_active, cols);
        return;
    }

    if (cols <= 0) return;
    if (!title) return;
    lebui_goto(1, 1);
    printf("%s", LEBUI_CLR_BAR);
    len = (int)strlen(title);
    printf("%.*s", cols, title);
    if (len > cols) len = cols;
    lebui_erase_chars(cols - len);
}

void lebui_draw_tabbar(const char **tabs, int count, int active, int cols) {
    int i;
    int len;
    int used;
    int tab_width;
    const char *hint;
    int hlen;

    if (cols <= 0) return;
    if (!tabs || count <= 0) {
        lebui_goto(1, 1);
        printf("%s", LEBUI_CLR_TITLE);
        lebui_erase_chars(cols);
        return;
    }
    if (active < 0) active = 0;
    if (active >= count) active = count - 1;
    lebui_goto(1, 1);
    printf("%s", LEBUI_CLR_TITLE);
    used = 0;
    for (i = 0; i < count; i++) {
        if (!tabs[i]) continue;
        len = (int)strlen(tabs[i]);
        tab_width = i == active ? 4 : 2;
        if (len > cols - used - tab_width) break;
        if (i == active) {
            printf("%s[ %s ]%s", LEBUI_CLR_BTN_SEL, tabs[i], LEBUI_CLR_TITLE);
        } else {
            printf(" %s ", tabs[i]);
        }
        used += len + tab_width;
        if (i < count - 1 && cols - used > 3) {
            printf(" | ");
            used += 3;
        }
    }
    hint = " <TAB> Switch ";
    hlen = (int)strlen(hint);
    if (used + hlen < cols) {
        lebui_erase_chars(cols - used - hlen);
        lebui_goto(1, cols - hlen + 1);
        printf("%s", hint);
    } else {
        lebui_erase_chars(cols - used);
    }
    printf("%s", LEBUI_CLR_NORMAL);
}

void lebui_draw_helpbar(const char *text, int row, int cols) {
    int len;

    if (row <= 0 || cols <= 0) return;
    if (!text) text = "";
    lebui_goto(row, 1);
    printf("%s", LEBUI_CLR_BAR);
    len = (int)strlen(text);
    if (len >= cols) len = cols - 1;
    if (len > 0) printf("%.*s", len, text);
    lebui_erase_chars(cols - len);
}

static void draw_box_shadow(int y, int x, int h, int w, const char *title,
                            int fill) {
    int r;

    if (h < 2 || w < 2) return;
    lebui_internal_draw_box(y, x, h, w, title, fill);

    printf("%s", LEBUI_CLR_SHADOW);
    for (r = 1; r < h; r++) {
        lebui_goto(y + r, x + w);
        putchar(' ');
    }

    lebui_goto(y + h, x + 1);
    lebui_erase_chars(w);
}

void lebui_draw_box_shadow(int y, int x, int h, int w, const char *title) {
    draw_box_shadow(y, x, h, w, title, 1);
}

void lebui_draw_frame_shadow(int y, int x, int h, int w, const char *title) {
    draw_box_shadow(y, x, h, w, title, 0);
}

void lebui_draw_screen(const char *titlebar, const char *helpbar,
                       int rows, int cols) {
    if (rows <= 0 || cols <= 0) return;
    printf("%s", LEBUI_CLR_MENU);
    lebui_clear();
    lebui_draw_titlebar(titlebar, cols);
    lebui_draw_helpbar(helpbar, rows, cols);
}
