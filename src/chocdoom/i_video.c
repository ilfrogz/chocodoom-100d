#include "doomdef.h"
#include "doomkeys.h"
#include "doomkeys.h"
#include "doomkeys.h"
#include "doomkeys.h"
#include "doomkeys.h"
#include "doomkeys.h"
#include "doomstat.h"
#include "i_system.h"
#include "v_video.h"
#include "m_argv.h"
#include "d_main.h"
#include "i_video.h"
#include "z_zone.h"
#include "g_game.h"
#include "dryos.h"
#include "bmp.h"
#include <module.h>

extern volatile bool doom_running;
extern volatile bool doom_quit_requested;
extern volatile bool doom_graphics_active;
extern void doom_request_exit(void);

byte *I_VideoBuffer = NULL;
boolean screensaver_mode = false;
boolean screenvisible = true;
int vanilla_keyboard_mapping = 1;
float mouse_acceleration = 2.0;
int mouse_threshold = 10;
int usemouse = 0;
int usegamma = 0;

static uint8_t ml_palette[256];

/* auto-release timers for 100d buttons */
#define NUM_HELD_KEYS 6
static const int held_doom_keys[NUM_HELD_KEYS] = {
    KEY_FIRE, KEY_UPARROW, KEY_DOWNARROW, KEY_LEFTARROW, KEY_RIGHTARROW, KEY_USE
};
static int held_release_ms[NUM_HELD_KEYS] = {0};
static int hold_boost_active = 0;

static void trigger_held_key(int idx, int duration_ms)
{
    event_t ev;
    int now = get_ms_clock();
    if (held_release_ms[idx] == 0)
    {
        ev.type = ev_keydown;
        ev.data1 = held_doom_keys[idx];
        ev.data2 = -1;
        ev.data3 = -1;
        D_PostEvent(&ev);
    }
    int final_ms = hold_boost_active ? ((idx == 3 || idx == 4) ? (duration_ms * 7) / 2 : (duration_ms * 4)) : duration_ms;
    held_release_ms[idx] = now + final_ms;
}

static void tap_key(int doom_key)
{
    event_t ev;
    ev.type = ev_keydown;
    ev.data1 = doom_key;
    ev.data2 = -1;
    ev.data3 = -1;
    D_PostEvent(&ev);

    ev.type = ev_keyup;
    D_PostEvent(&ev);
}

/* 100 percent verified canon digic 5 palette for cdoom_cl */
static const struct { uint8_t idx, r, g, b; } digic5_base[] = {
    { 0x01, 255, 255, 255 },
    { 0x02,   0,   0,   0 },
    { 0x26,  16,  16,  16 },
    { 0x05,   0, 200, 200 },
    { 0x06,  35, 130,  35 },
    { 0x07,  75, 220,  75 },
    { 0x08, 210,  25,  25 },
    { 0x09,  85, 155, 245 },
    { 0x0B,  12,  35, 115 },
    { 0x0C, 120,  15,  15 },
    { 0x0E, 195,  45, 195 },
    { 0x0F, 235, 210,  35 },
    { 0x13, 235, 125,  25 },
    {   21,  25,  70,  25 },
    {   22,  45, 105,  45 },
    {   23, 125,  90,  55 },
    {   24,  20,  70,  80 },
    {   25,  35, 105, 115 },
};

int I_GetPaletteIndex(int r, int g, int b)
{
    int best = 0x02;
    int best_diff = 0x7FFFFFFF;
    int n = (int)(sizeof(digic5_base) / sizeof(digic5_base[0]));

    for (int i = 0; i < n; i++)
    {
        int dr = r - digic5_base[i].r;
        int dg = g - digic5_base[i].g;
        int db = b - digic5_base[i].b;
        int diff = dr * dr * 3 + dg * dg * 3 + db * db * 3;
        if (digic5_base[i].idx == 23)        diff = (diff * 155) / 100;
        else if (digic5_base[i].idx == 0x0F) diff = (diff * 25) / 100;
        else if (digic5_base[i].idx == 0x01) diff = (diff * 41) / 100;
        else if (digic5_base[i].idx == 0x09) diff = (diff * 22) / 100;
        else if (digic5_base[i].idx == 0x0B) diff = (diff * 45) / 100;
        else if (digic5_base[i].idx == 0x05 || digic5_base[i].idx == 24 || digic5_base[i].idx == 25) diff = (diff * 48) / 100;
        else if (digic5_base[i].idx == 0x08) diff = (diff * 55) / 100;
        else if (digic5_base[i].idx == 0x13) diff = (diff * 110) / 100;
        else if (digic5_base[i].idx == 0x02) diff = (diff * 52) / 100;
        else if (digic5_base[i].idx == 0x26) diff = (diff * 80) / 100;
        else if (digic5_base[i].idx == 0x0C) diff = (diff * 85) / 100;
        else if (digic5_base[i].idx == 0x06 || digic5_base[i].idx == 0x07) diff = (diff * 110) / 100;
        else if (digic5_base[i].idx == 21 || digic5_base[i].idx == 22) diff = (diff * 115) / 100;
        if (diff < best_diff)
        {
            best_diff = diff;
            best = digic5_base[i].idx;
        }
    }

    for (int idx = 38; idx <= 79; idx++)
    {
        int lum = ((idx - 38) * 300) / 41;
        if (lum > 255) lum = 255;
        int dr = r - lum;
        int dg = g - lum;
        int db = b - lum;
        int diff = dr * dr * 3 + dg * dg * 3 + db * db * 3;
        diff = (diff * 72) / 100;
        if (diff < best_diff)
        {
            best_diff = diff;
            best = idx;
        }
    }
    return best;
}

void I_InitGraphics(void)
{
    I_VideoBuffer = (byte *)Z_Malloc(SCREENWIDTH * SCREENHEIGHT, PU_STATIC, NULL);
    memset(I_VideoBuffer, 0, SCREENWIDTH * SCREENHEIGHT);
    doom_graphics_active = true;
    clrscr();
}

void I_ShutdownGraphics(void)
{
    doom_graphics_active = false;
}

void I_StartFrame(void) {}

void I_StartTic(void)
{
    if (doom_quit_requested)
    {
        I_Quit();
    }

    int now = get_ms_clock();
    for (int i = 0; i < NUM_HELD_KEYS; i++)
    {
        if (held_release_ms[i] != 0 && now >= held_release_ms[i])
        {
            event_t ev;
            ev.type = ev_keyup;
            ev.data1 = held_doom_keys[i];
            ev.data2 = -1;
            ev.data3 = -1;
            D_PostEvent(&ev);
            held_release_ms[i] = 0;
        }
    }
}

void I_UpdateNoBlit(void) {}

void I_FinishUpdate(void)
{
    if (!doom_running || doom_quit_requested) return;

    uint8_t *bmp = bmp_vram();
    if (!bmp || !I_VideoBuffer) return;

    const int x_offset = 40;
    const int y_offset = 40;

    for (int y = 0; y < SCREENHEIGHT; y++)
    {
        const byte *src = I_VideoBuffer + y * SCREENWIDTH;
        uint8_t *dst1 = bmp + (y_offset + y * 2) * BMPPITCH + x_offset;
        uint8_t *dst2 = dst1 + BMPPITCH;

        for (int x = 0; x < SCREENWIDTH; x++)
        {
            uint8_t c = ml_palette[src[x]];
            dst1[0] = c;
            dst1[1] = c;
            dst2[0] = c;
            dst2[1] = c;
            dst1 += 2;
            dst2 += 2;
        }
    }
}

void I_ReadScreen(byte *scr)
{
    memcpy(scr, I_VideoBuffer, SCREENWIDTH * SCREENHEIGHT);
}

typedef struct { byte r; byte g; byte b; } col_t;

void I_SetPalette(byte *palette)
{
    for (int i = 0; i < 256; i++)
    {
        col_t *c = (col_t *)palette;
        int r = gammatable[usegamma][c->r];
        int g = gammatable[usegamma][c->g];
        int b = gammatable[usegamma][c->b];
        ml_palette[i] = (uint8_t)I_GetPaletteIndex(r, g, b);
        palette += 3;
    }
}

void I_BeginRead(void) {}
void I_EndRead(void) {}
void I_SetWindowTitle(char *title) {}
void I_GraphicsCheckCommandLine(void) {}
void I_SetGrabMouseCallback(grabmouse_callback_t func) {}
void I_EnableLoadingDisk(void) {}
void I_BindVideoVariables(void) {}
void I_DisplayFPSDots(boolean dots_on) {}
void I_CheckIsScreensaver(void) {}

unsigned int doom_keypress_cbr(unsigned int key)
{
    if (!doom_running) return 1;

    switch (key)
    {
        case MODULE_KEY_PRESS_UP:
            trigger_held_key(1, 450);
            return 0;
        case MODULE_KEY_PRESS_DOWN:
            trigger_held_key(2, 450);
            return 0;
        case MODULE_KEY_PRESS_LEFT:
            trigger_held_key(3, 180);
            return 0;
        case MODULE_KEY_PRESS_RIGHT:
            trigger_held_key(4, 180);
            return 0;
        case MODULE_KEY_UNPRESS_UDLR:
            for (int i = 1; i <= 4; i++)
            {
                if (held_release_ms[i] != 0) held_release_ms[i] = get_ms_clock();
            }
            return 0;

        case MODULE_KEY_PRESS_SET:
            trigger_held_key(0, 150);
            return 0;
        case MODULE_KEY_UNPRESS_SET:
            if (held_release_ms[0] != 0) held_release_ms[0] = get_ms_clock();
            return 0;

        case MODULE_KEY_PRESS_ZOOMIN:
        case MODULE_KEY_PRESS_HALFSHUTTER:
            hold_boost_active = !hold_boost_active;
            {
                int now = get_ms_clock();
                for (int i = 0; i < NUM_HELD_KEYS; i++)
                {
                    if (held_release_ms[i] > now)
                        held_release_ms[i] += 600;
                }
            }
            return 0;

        case MODULE_KEY_INFO:
            if (global_next_weapon) *global_next_weapon = 1;
            return 0;

        case MODULE_KEY_PLAY:
            tap_key(KEY_ENTER);
            trigger_held_key(5, 180);
            return 0;

        case MODULE_KEY_TRASH:
        case MODULE_KEY_PRESS_DP:
            tap_key(KEY_ESCAPE);
            return 0;

        case MODULE_KEY_MENU:
            doom_request_exit();
            return 0;

        case MODULE_KEY_WHEEL_LEFT:
        case MODULE_KEY_WHEEL_RIGHT:
        case MODULE_KEY_WHEEL_UP:
        case MODULE_KEY_WHEEL_DOWN:
            return 0;

        default:
            return 0;
    }
}
