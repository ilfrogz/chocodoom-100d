#include <module.h>
#include <dryos.h>
#include <bmp.h>
#include <menu.h>
#include <stdarg.h>

extern void D_DoomMain(void);
extern unsigned int doom_keypress_cbr(unsigned int key);
extern int menu_redraw_blocked;

volatile bool doom_running = false;
volatile bool doom_quit_requested = false;
volatile bool doom_graphics_active = false;
static int console_y = 20;

void uart_printf(const char *fmt, ...)
{
    if (doom_quit_requested || !doom_running) return;

    char buf[128];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);

    bmp_printf(FONT_MED, 20, console_y, "%s", buf);
    console_y += 18;
    if (console_y > 420) { clrscr(); console_y = 20; }
}

void doom_request_exit(void)
{
    doom_quit_requested = true;
    doom_running = false;
    doom_graphics_active = false;
    msleep(50);
    menu_redraw_blocked = 0;
    clrscr();
    redraw();
}

static void doom_task(void *unused)
{
    doom_running = true;
    doom_quit_requested = false;
    doom_graphics_active = false;
    console_y = 20;
    menu_redraw_blocked = 1;
    clrscr();
    uart_printf("Starting Chocolate Doom on 100D...");
    D_DoomMain();
    doom_request_exit();
}

static MENU_SELECT_FUNC(doom_start)
{
    if (!doom_running)
    {
        task_create("DOOM", 0x1e, 0x8000, doom_task, 0);
    }
}

static struct menu_entry doom_menu[] =
{
    {
        .name = "Chocolate Doom (Color)",
        .select = doom_start,
        .help = "Run Doom (MENU = Exit back to ML)",
    }
};

static unsigned int doom_init()
{
    menu_add("Games", doom_menu, COUNT(doom_menu));
    return 0;
}

static unsigned int doom_deinit()
{
    return 0;
}

static unsigned int doom_keypress(unsigned int key)
{
    if (!doom_running || doom_quit_requested)
        return 1;
    return doom_keypress_cbr(key);
}

void *_AllocateMemory(size_t size)
{
    return fio_malloc(size);
}

void _FreeMemory(void *ptr)
{
    if (ptr) fio_free(ptr);
}

int strncasecmp(const char *s1, const char *s2, size_t n)
{
    while (n-- > 0)
    {
        unsigned char c1 = (unsigned char)*s1++;
        unsigned char c2 = (unsigned char)*s2++;
        if (c1 >= 'A' && c1 <= 'Z') c1 += 32;
        if (c2 >= 'A' && c2 <= 'Z') c2 += 32;
        if (c1 != c2) return c1 - c2;
        if (c1 == '\0') return 0;
    }
    return 0;
}

double atof(const char *s)
{
    double res = 0.0, sign = 1.0, frac = 0.1;
    while (*s == ' ' || *s == '\t') s++;
    if (*s == '-') { sign = -1.0; s++; }
    else if (*s == '+') s++;
    while (*s >= '0' && *s <= '9') { res = res * 10.0 + (*s++ - '0'); }
    if (*s == '.')
    {
        s++;
        while (*s >= '0' && *s <= '9') { res += (*s++ - '0') * frac; frac *= 0.1; }
    }
    return sign * res;
}

MODULE_INFO_START()
    MODULE_INIT(doom_init)
    MODULE_DEINIT(doom_deinit)
MODULE_INFO_END()

MODULE_CBRS_START()
    MODULE_CBR(CBR_KEYPRESS, doom_keypress, 0)
MODULE_CBRS_END()
