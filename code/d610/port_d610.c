/* M-Film's film shelf on the D610: what fos.h asks of a camera. Started by first5.c from
 * "Save settings". Shows its 720 x 480 screen at 640 x 427 through the menu's drawing
 * buffer, takes the buttons from the menu's own queue, and puts both back at the end.
 * Nothing here writes to the camera's flash. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fos.h"
#include "fos_ui.h"
#include "fos_dev.h"
#include "fw_d610_104.h"
extern char mod_end[], work_end[];
#define fw_ms()     (((unsigned (*)(void)) 0x00040A38)())
#define STACK_SIZE  0x10000
#define get_vram    ((int (*)(int, int, void **, int)) 0x001C3EE4)     /* DisplayApi_GetVram: 1 fine */
#define put_vram    ((int (*)(int, int, void **, int)) 0x001C4554)     /* DisplayApi_Update */
#define copy_vram   ((int (*)(void *, unsigned)) 0x00178E40)
#define next_key    ((unsigned (*)(int *, int)) 0x00116CFE)            /* the buttons held; got 1: a change from the queue */
#define drop_keys   ((void (*)(void)) 0x00116C8A)
#define KEY_STOP    0x80000u        /* the menu is to close */
#define SCREEN      0xDF8B0580u     /* 640 x 480: Y, then Cb and Cr at half width */
#define PIC         0x96000
#define TOP         26              /* black rows above and below */
#define ROWS        427
#define IDLE_MS     (5 * 60 * 1000)

/* what the screen says: Spanish, or English with -DMF_ENGLISH (build.sh en). The log stays in Spanish */
#ifdef MF_ENGLISH
#define L(es, en) en
#else
#define L(es, en) es
#endif

static int drive, stop; static unsigned t0, last_key;

/* a first-fit heap after the module */
struct blk { int size; int free; };
static char *heap, *heap_top; static int used, peak;
void *fos_port_alloc(int size)
{
    if (size < 0 || size > 0xA00000) return 0;
    size = (size + 15) & ~7;
    for (char *p = heap; p < heap_top; p += sizeof(struct blk) + ((struct blk *) p)->size)
    {
        struct blk *b = (struct blk *) p, *n;
        if (!b->free) continue;
        while ((char *) (n = (struct blk *) (p + sizeof(*b) + b->size)) < heap_top && n->free) b->size += (int) sizeof(*n) + n->size;
        if (b->size < size) continue;
        if (b->size > size + 64)
        {
            n = (struct blk *) (p + sizeof(*b) + size);
            n->size = b->size - size - (int) sizeof(*n); n->free = 1; b->size = size;
        }
        b->free = 0; used += b->size; if (used > peak) peak = used;
        return b + 1;
    }
    return 0;
}
void fos_port_free(void *p) { if (p) { struct blk *b = (struct blk *) p - 1; b->free = 1; used -= b->size; } }
void *fos_port_keep(int n) { return fos_port_alloc(n); }
void fos_port_unkeep(void *p) { fos_port_free(p); }

/* ---------------------------------------------------------------- the card */

#define BOUNCE 0x8000
#define bounce ((char *) 0xDF8A8580u)
/* M-Film's files, all in the card's root here: ML/DATA/... by their own names; nothing else yet */
void *fos_port_open(const char *path, int write)
{
    char p[40]; const char *b = strrchr(path, '/');
    if (!strstr(path, "ML/DATA/") || write || strlen(b + 1) > 12) return 0;
    snprintf(p, sizeof(p), "%c:\\%s", drive, b + 1);
    int fd = fw_open(p, 0, 0);
    return fd < 0 ? 0 : (void *) (fd + 1);
}
int fos_port_read(void *f, void *b, int n)
{
    int done = 0;
    while (done < n)
    {
        int want = n - done < BOUNCE ? n - done : BOUNCE, got = 0;
        if (fw_read((int) f - 1, bounce, want, &got)) return -1;
        memcpy((char *) b + done, bounce, (size_t) got); done += got;
        if (got < want) break;
    }
    return done;
}
int fos_port_write(void *f, const void *b, int n)
{
    int done = 0;
    while (done < n)
    {
        int want = n - done < BOUNCE ? n - done : BOUNCE, put = 0;
        memcpy(bounce, (const char *) b + done, (size_t) want);
        if (fw_write((int) f - 1, bounce, want, &put) || put != want) return -1;
        done += put;
    }
    return done;
}
int fos_port_seek(void *f, int o) { int at; return fw_seek((int) f - 1, o, 0, &at) == 0 ? 0 : -1; }
void fos_port_close(void *f) { if (f) fw_close((int) f - 1); }
int fos_port_remove(const char *path) { (void) path; return -1; }
int fos_port_mkdir(const char *path) { (void) path; return -1; }
int fos_port_list(const char *d, int (*fn)(void *, const char *, int), void *c) { (void) d; (void) fn; (void) c; return -1; }
int fos_port_listed_size(void) { return 0; }
int fos_port_size(const char *path)
{
    void *f = fos_port_open(path, 0); int n = 0, got = BOUNCE;
    if (!f) return -1;
    while (got == BOUNCE) { got = 0; if (fw_read((int) f - 1, bounce, BOUNCE, &got)) { n = -1; break; } n += got; }
    fos_port_close(f); return n;
}
static char card[] = "A:/";
const char *fos_port_card(void) { return card; }
static void save(const char *name, const void *d, int n)
{
    char p[24]; snprintf(p, sizeof(p), "%c:\\%s", drive, name);
    int fd = fw_create(p, 0); if (fd < 0) return;
    fos_port_write((void *) (fd + 1), d, n); fw_close(fd);
}
static char logtext[8000]; static int loglen;
void fos_port_log(const char *m)            /* kept in memory: writing it out takes time */
{
    if (loglen > (int) sizeof(logtext) - 300) return;
    loglen += snprintf(logtext + loglen, sizeof(logtext) - (size_t) loglen, "%u ms  %.200s\r\n", fw_ms() - t0, m);
}
static void log_out(void) { save("MFILM.LOG", logtext, loglen); }

/* ---------------------------------------------------------------- time and the camera */

int fos_port_ms(void) { return (int) fw_ms(); }
static void rest(int ms)
{
    register int r4 __asm__("r4") = ms, r12 __asm__("r12") = -0x55;
    __asm__ volatile("int #0x40\n\tnop" : "+r"(r4), "+r"(r12) : : "r0", "r1", "r2", "r3", "r5", "r6", "r7", "r13", "memory");
}
/* µITRON's own calls, as the firmware makes them (0x5E884: it goes to 0x16 for its own long jobs) */
static int own_pri(void)
{
    static volatile int pk[4]; pk[1] = 0;
    register volatile int *r4 __asm__("r4") = pk; register int r5 __asm__("r5") = 0, r12 __asm__("r12") = -0x14;
    __asm__ volatile("int #0x40\n\tnop" : "+r"(r4), "+r"(r5), "+r"(r12) : : "r0", "r1", "r2", "r3", "r6", "r7", "r13", "memory");
    return r12 ? 0 : pk[1];
}
static int set_pri(int p)
{
    register int r4 __asm__("r4") = 0, r5 __asm__("r5") = p, r12 __asm__("r12") = -0x1B;
    __asm__ volatile("int #0x40\n\tnop" : "+r"(r4), "+r"(r5), "+r"(r12) : : "r0", "r1", "r2", "r3", "r6", "r7", "r13", "memory");
    return r12;
}
void fos_port_sleep(int ms) { rest(ms < 10 ? 10 : ms); }
int fos_port_dev_cap(void) { return 0; }
const char *fos_port_model(void) { return "Nikon D610"; }
const char *fos_port_version(void) { return MFILM_VERSION; }
void fos_port_clock(char *b, int n) { if (n) b[0] = 0; }
int fos_port_battery(int *exact) { if (exact) *exact = 0; return -1; }
int fos_port_lens_manual(void) { return 0; }
const char *fos_port_lens_name(void) { return ""; }
void fos_port_stat(const struct fos_stat *s)
{
    char m[200]; if (!s->frames && !s->open_ms) return;
    snprintf(m, sizeof(m), "%d imagenes: dibujar %d ms, carretes %d, pantalla %d, etiquetas %d (%d ms), peor %d, primera %d", s->frames,
             s->draw_ms, s->cans_ms, s->present_ms, s->labels, s->labels_ms, s->worst_ms, s->open_ms);
    fos_port_log(m);
}

/* ---------------------------------------------------------------- what is kept on the card */

#define KEPT_MAGIC 0x4D465331
static struct { int magic, size; int set[FS_COUNT]; struct fos_roll roll; unsigned key[6]; } kept;
static int kept_new;
void fos_port_roll(struct fos_roll *r) { *r = kept.roll; }
int fos_port_get(int s)
{
    switch (s)          /* what this camera's M-Film cannot set yet: not shown */
    {
        case FS_SCR_FLIP: case FS_EXPSIM: case FS_CANON_OFF: case FS_ISO_LOCK: case FS_FLASH: return -1;
        case FS_CAM_LANG: return L(FOS_LANG_ES, FOS_LANG_EN);
        case FS_CAF: case FS_FADE: return 0;
    }
    return s >= 0 && s < FS_COUNT ? kept.set[s] : 0;
}
void fos_port_set(int s, int v) { if (s >= 0 && s < FS_COUNT && kept.set[s] != v) { kept.set[s] = v; kept_new = 1; } }
void fos_port_action(int a, int x, int y)
{
    if (a == FA_LOAD)
    {
        struct fos_roll *r = &kept.roll;
        int n = r->number + 1; memset(r, 0, sizeof(*r));
        r->loaded = 1; r->number = n; r->film = x; r->exposures = fos_exposure_choices[y]; kept_new = 1;
        char m[80]; snprintf(m, sizeof(m), "carrete elegido: %s (%s)", fos_films[x].name, fos_films[x].key); fos_port_log(m);
    }
    else if (a == FA_REWIND) { kept.roll.loaded = 0; kept_new = 1; }
}

/* ---------------------------------------------------------------- the screen */

static uint8_t ty[9][256], tcb[256], tcr[256];      /* ty[k]: a palette entry's Y at k/8 */
static void pal_set(int i, uint32_t c)
{
    int r = (int) (c >> 16 & 255), g = (int) (c >> 8 & 255), b = (int) (c & 255);
    int y = (77 * r + 150 * g + 29 * b + 128) >> 8;
    for (int k = 0; k < 9; k++) ty[k][i] = (uint8_t) ((y * k + 4) >> 3);
    tcb[i] = (uint8_t) fos_clamp(128 + ((b - y) * 144 + 128) / 256, 0, 255);
    tcr[i] = (uint8_t) fos_clamp(128 + ((r - y) * 183 + 128) / 256, 0, 255);
}
static int pal_new;
static void packet_keys(void);
void fos_port_palette(void) { for (int i = 0; i < 256; i++) pal_set(i, i && i < 255 ? fos_pal[i] : 0); pal_new = 1; }
void fos_port_photo(const uint8_t (*pal)[3], int n, int k)
{
    for (int i = 0; i < 256; i++)
    {
        const uint8_t *c = i && i <= n ? pal[i - 1] : i >= FOS_FIXED_BASE && i < FOS_FIXED_BASE + FOS_FIXED_N ? fos_fixed_rgb[i - FOS_FIXED_BASE] : (const uint8_t *) "\0\0\0";
        pal_set(i, (uint32_t) (c[0] * k >> 8) << 16 | (uint32_t) (c[1] * k >> 8) << 8 | (uint32_t) (c[2] * k >> 8));
    }
    pal_new = 1;
}
static uint8_t *shown;                  /* the rows as M-Film gave them, for the ones beside a change */
static int show(void)
{
    static void *v; v = 0;
    if (!get_vram(0, 0, &v, 0) || !v) { stop = 1; fos_port_log("sin pantalla"); return 0; }
    copy_vram(v, SCREEN); return put_vram(0, 0, &v, 0);
}
/* nine pixels become eight, each blended from the two it lies across */
static void across(const uint8_t *s, uint32_t *out)
{
    uint8_t *o = (uint8_t *) out;
    for (int i = 0; i < 80; i++, s += 9, o += 8)
    {
        o[0] = ty[8][s[0]];             o[1] = (uint8_t) (ty[7][s[1]] + ty[1][s[2]]);
        o[2] = (uint8_t) (ty[6][s[2]] + ty[2][s[3]]); o[3] = (uint8_t) (ty[5][s[3]] + ty[3][s[4]]);
        o[4] = (uint8_t) (ty[4][s[4]] + ty[4][s[5]]); o[5] = (uint8_t) (ty[3][s[5]] + ty[5][s[6]]);
        o[6] = (uint8_t) (ty[2][s[6]] + ty[6][s[7]]); o[7] = (uint8_t) (ty[1][s[7]] + ty[7][s[8]]);
    }
}
static uint8_t fresh[FOS_H + 1];        /* source rows that changed */
static void draw_rows(int y0, int y1)
{
    static uint32_t buf[2][160]; int have[2] = { -1, -1 };
    int j0 = fos_clamp((y0 - 1) * 8 / 9 - 1, 0, ROWS), j1 = fos_clamp(y1 * 8 / 9 + 2, 0, ROWS);
    for (int j = j0; j < j1; j++)
    {
        int n = j * 9, a = n >> 3, f = n & 7, b = a + 1 < FOS_H ? a + 1 : a;
        if (!fresh[a] && !(f && fresh[b])) continue;
        uint32_t *o = (uint32_t *) (SCREEN + (unsigned) (j + TOP) * 640), *A = buf[a & 1], *B = buf[b & 1];
        if (have[a & 1] != a) { across(shown + a * FOS_W, A); have[a & 1] = a; }
        if (!f) memcpy(o, A, 640);
        else
        {
            if (have[b & 1] != b) { across(shown + b * FOS_W, B); have[b & 1] = b; }
            unsigned g = (unsigned) f, h = 8 - g;
            for (int i = 0; i < 160; i++)
            {
                uint32_t p = A[i], q = B[i];
                if (p == q) { o[i] = p; continue; }
                o[i] = (((p & 0xFF00FFu) * h + (q & 0xFF00FFu) * g) >> 3 & 0xFF00FFu) | (((p >> 8 & 0xFF00FFu) * h + (q >> 8 & 0xFF00FFu) * g) << 5 & 0xFF00FF00u);
            }
        }
        const uint8_t *s = shown + (f < 4 ? a : b) * FOS_W;
        uint8_t *u = (uint8_t *) (SCREEN + 0x4B000u + (unsigned) (j + TOP) * 320), *w = u + 0x25800;
        for (int i = 0; i < 80; i++, s += 9, u += 4, w += 4)
        {
            u[0] = tcb[s[0]]; w[0] = tcr[s[0]]; u[1] = tcb[s[2]]; w[1] = tcr[s[2]];
            u[2] = tcb[s[5]]; w[2] = tcr[s[5]]; u[3] = tcb[s[7]]; w[3] = tcr[s[7]];
        }
    }
}
void fos_port_present(const uint8_t *rows, int pitch, int y0, int y1)
{
    if (stop) return;
    int any = 0;
    memset(fresh, 0, sizeof(fresh));
    for (int y = y0; y < y1; y++, rows += pitch)
    {
        uint32_t *o = (uint32_t *) (shown + y * FOS_W); const uint32_t *n = (const uint32_t *) rows; int i = 0;
        if ((uint32_t) rows & 3) { if (memcmp(o, rows, FOS_W)) { memcpy(o, rows, FOS_W); fresh[y] = 1; any = 1; } continue; }
        while (i < FOS_W / 4 && o[i] == n[i]) i++;
        if (i == FOS_W / 4) continue;
        for (; i < FOS_W / 4; i++) o[i] = n[i];
        fresh[y] = 1; any = 1;
    }
    packet_keys();
    if (pal_new) { memset(fresh, 1, sizeof(fresh)); y0 = 0; y1 = FOS_H; pal_new = 0; any = 1; }
    if (any) { draw_rows(y0, y1); packet_keys(); show(); }
}

/* ---------------------------------------------------------------- the buttons */

static unsigned held; static int qkey[16], qn, qat;
static void queue(int k) { if (qn < 16) { qkey[(qat + qn) & 15] = k; qn++; } }
static const int fk[6] = { FK_UP, FK_DOWN, FK_LEFT, FK_RIGHT, FK_SET, FK_MENU };
/* A button goes down once, whichever way it is seen first: the menu's queue, or the packet the
 * camera's other processor sends about nine times a second, which comes in even when the
 * firmware passes nothing on to the menu */
static int down_by[6], seen[2]; static unsigned down_at[6];
static void button(int i, int way, int on)
{
    int was = down_by[i];
    if (on) down_by[i] |= way; else down_by[i] &= ~way;
    if (on && !was)
    {
        unsigned t = fw_ms(); last_key = t;
        if (seen[way - 1]++ < 12) { char m[60]; snprintf(m, sizeof(m), "boton %d por %s", i, way == 1 ? "cola" : "paquete"); fos_port_log(m); }
        if (t - down_at[i] < 180) return;           /* the other way, late */
        down_at[i] = t; queue(fk[i]);
    }
    if (on) down_at[i] = fw_ms();
    if (!on && was && !down_by[i] && i < 4) queue(fk[i] | FK_RELEASE);
}
static void packet_keys(void)
{
    static const unsigned char word[6] = { 0, 0, 0, 0, 1, 1 };
    static const unsigned bit[6] = { 0x20000000u, 0x10000000u, 0x40000000u, 0x80000000u, 0x100u, 0x80u };
    static unsigned was;
    const volatile unsigned *p = (const volatile unsigned *) 0x9E453538u; unsigned now = 0;
    for (int i = 0; i < 6; i++) if (p[word[i]] & bit[i]) now |= 1u << i;
    for (int i = 0; i < 6; i++) if ((now ^ was) & 1u << i) button(i, 2, (int) (now >> i & 1));
    was = now;
}
static void changed(unsigned s)
{
    unsigned down = s & ~held, up = held & ~s; held = s;
    if (down) last_key = fw_ms();
    for (int i = 0; i < 6; i++)
    {
        if (!kept.key[i]) continue;
        if (down & kept.key[i]) button(i, 1, 1);
        if (up & kept.key[i]) button(i, 1, 0);
        down &= ~kept.key[i];
    }
    static const int dial[4] = { FK_DIAL_L, FK_DIAL_R, FK_WHEEL_L, FK_WHEEL_R };    /* how the firmware counts its two dials; not seen yet */
    for (int i = 0; i < 4; i++) if (down & 1u << i) queue(dial[i]);
}
static void poll_keys(void)
{
    int got; unsigned s;
    for (int i = 0; i < 20; i++)
    {
        got = 0; s = next_key(&got, 0);
        if (s == KEY_STOP) { stop = 1; fos_port_log("el menu pide cerrar"); return; }
        if (s != held) changed(s);
        if (!got) break;
    }
    packet_keys();
}
/* how the firmware sees things, now and then, and the log on the card while nothing moves */
static unsigned turns, longest;
static void watch(void)
{
    static unsigned last, told, saved; unsigned t = fw_ms();
    if (last && t - last > longest) longest = t - last;
    last = t; turns++;
    if (t - told >= 10000)
    {
        const volatile unsigned *q = (const volatile unsigned *) 0x9E453538u; char m[160];
        snprintf(m, sizeof(m), "vueltas %u, mayor %u ms, menu %02X %08X cola %u/%u, paquete %08X %08X", turns, longest, *(volatile unsigned char *) 0x9E3D2AFEu,
                 *(volatile unsigned *) 0x9E3D28D8u, *(volatile unsigned *) 0x9E3D2A90u, *(volatile unsigned *) 0x9E3D2A94u, q[0], q[1]);
        if (loglen < 6500) fos_port_log(m);
        told = t; turns = longest = 0;
    }
    if (t - saved >= 20000 && t - last_key > 4000) { saved = t; log_out(); last = fw_ms(); }
}
int fos_port_key(void)
{
    if (!qn) poll_keys();
    if (!qn) return FK_NONE;
    int k = qkey[qat]; qat = (qat + 1) & 15; qn--; return k;
}
int fos_port_abort(void)
{
    watch();
    if (!stop && fw_ms() - last_key > (seen[0] || seen[1] ? IDLE_MS : 120000u)) { stop = 1; fos_port_log("sin botones: cierra"); }
    return stop;
}

/* the first time: which code each button has. Any that isn't pressed in 20 seconds is left out */
static void packet(const char *what)
{
    const volatile unsigned *p = (const volatile unsigned *) 0x9E453538u; char m[120];
    snprintf(m, sizeof(m), "%s: %08X, %08X %08X %08X %08X", what, held, p[0], p[1], p[2], p[3]); fos_port_log(m);
}
static int learn(void)
{
    static const char *const names[6] = { L("ARRIBA", "UP"), L("ABAJO", "DOWN"), L("IZQUIERDA", "LEFT"), L("DERECHA", "RIGHT"), "OK", "MENU" };
    struct fos_canvas c; uint8_t *px = fos_port_alloc(FOS_W * FOS_H); int n = 0;
    if (!px) return 0;
    fos_canvas_init(&c, px, FOS_W, FOS_W, FOS_H);
    memset(kept.key, 0, sizeof(kept.key));
    for (int i = 0; i < 6 && !stop; i++)
    {
        char m[40]; int again = 0;
        fos_fill(&c, 0, 0, FOS_W, FOS_H, C_BG);
        fos_text_c(&c, &fos_font_sm, 360, 130, "M-FILM  -  NIKON D610", C_ACCENT, OPAQUE, 40);
        snprintf(m, sizeof(m), L("Pulsa %s", "Press %s"), names[i]); fos_text_c(&c, &fos_font_xl, 360, 250, m, C_TEXT, OPAQUE, 0);
        snprintf(m, sizeof(m), L("%d de 6", "%d of 6"), i + 1); fos_text_c(&c, &fos_font_sm, 360, 300, m, C_TEXT2, OPAQUE, 0);
        fos_port_present(px, FOS_W, 0, FOS_H);
        unsigned t = fw_ms();
        while (fw_ms() - t < 20000 && !stop)
        {
            int got = 0; unsigned s = next_key(&got, 0), d = s & ~held;
            if (s == KEY_STOP) { stop = 1; fos_port_log("el menu pide cerrar"); break; }
            if (s != held) { held = s; packet(names[i]); }
            if (!d || (d & (d - 1)) || d < 16) { rest(10); continue; }
            int dup = 0; for (int j = 0; j < i; j++) dup |= kept.key[j] == d;
            if (dup)
            {
                if (!again++) { fos_text_c(&c, &fos_font_sm, 360, 350, L("Ese ya lo tengo", "I already have that one"), C_ACCENT, OPAQUE, 0); fos_port_present(px, FOS_W, 300, 380); }
                continue;
            }
            kept.key[i] = d; n++;
            /* until it is let go */
            unsigned r = fw_ms(); while (held && fw_ms() - r < 3000) { got = 0; s = next_key(&got, 0); if (s == KEY_STOP) { stop = 1; break; } held = s; rest(10); }
            break;
        }
        if (!kept.key[i]) { packet("sin respuesta"); }
    }
    fos_port_free(px); log_out();
    if (!kept.key[4]) kept.key[4] = 0;
    return n >= 3 && kept.key[4];
}

#include "sidecar.h"

/* newlib's go a byte at a time */
__attribute__((optimize("no-tree-loop-distribute-patterns"))) void *memcpy(void *restrict d, const void *restrict s, size_t n)
{
    uint8_t *a = d; const uint8_t *b = s;
    if ((((unsigned) a ^ (unsigned) b) & 3) == 0)
    {
        for (; n && ((unsigned) a & 3); n--) *a++ = *b++;
        uint32_t *p = (uint32_t *) a; const uint32_t *q = (const uint32_t *) b;
        for (; n >= 32; n -= 32, p += 8, q += 8) { p[0] = q[0]; p[1] = q[1]; p[2] = q[2]; p[3] = q[3]; p[4] = q[4]; p[5] = q[5]; p[6] = q[6]; p[7] = q[7]; }
        for (; n >= 4; n -= 4) *p++ = *q++;
        a = (uint8_t *) p; b = (const uint8_t *) q;
    }
    for (; n >= 4; n -= 4, a += 4, b += 4) { a[0] = b[0]; a[1] = b[1]; a[2] = b[2]; a[3] = b[3]; }
    while (n--) *a++ = *b++;
    return d;
}
__attribute__((optimize("no-tree-loop-distribute-patterns"))) void *memset(void *d, int c, size_t n)
{
    uint8_t *a = d; uint32_t w = (uint32_t) (c & 255) * 0x01010101u;
    for (; n && ((unsigned) a & 3); n--) *a++ = (uint8_t) c;
    uint32_t *p = (uint32_t *) a;
    for (; n >= 32; n -= 32, p += 8) { p[0] = w; p[1] = w; p[2] = w; p[3] = w; p[4] = w; p[5] = w; p[6] = w; p[7] = w; }
    for (; n >= 4; n -= 4) *p++ = w;
    for (a = (uint8_t *) p; n--; ) *a++ = (uint8_t) c;
    return d;
}

/* newlib wants these */
void *_sbrk(int n) { static char h[65536], *p = h; char *o = p; if (p + n > h + sizeof(h)) return (void *) -1; p += n; return o; }
int _write(int f, const char *b, int n) { (void) f; (void) b; return n; }
int _read(int f, char *b, int n) { (void) f; (void) b; (void) n; return 0; }
int _close(int f) { (void) f; return -1; } int _lseek(int f, int o, int w) { (void) f; (void) o; (void) w; return -1; }
int _fstat(int f, void *s) { (void) f; (void) s; return -1; } int _isatty(int f) { (void) f; return 1; }
void _exit(int n) { (void) n; for (;;) { } } int _kill(int a, int b) { (void) a; (void) b; return -1; } int _getpid(void) { return 1; }

static uint8_t *whole(const char *path, int *size)
{
    *size = fos_port_size(path); if (*size <= 0) return 0;
    uint8_t *b = fos_port_alloc(*size); void *f = fos_port_open(path, 0);
    if (b && f && fos_port_read(f, b, *size) != *size) b = 0;
    fos_port_close(f); return b;
}
int module_main(int drv)
{
    drive = drv; card[0] = (char) drv; t0 = last_key = fw_ms();
    heap = (char *) (((unsigned) mod_end + 31) & ~31u); heap_top = (char *) ((unsigned) work_end - STACK_SIZE);
    ((struct blk *) heap)->size = (int) (heap_top - heap) - (int) sizeof(struct blk); ((struct blk *) heap)->free = 1;
    int n; uint8_t *b; char m[100];
    fos_port_log("M-Film " MFILM_VERSION " en la D610, prueba 12"); log_out();
    uint32_t *back = fos_port_alloc(PIC); shown = fos_port_alloc(FOS_W * FOS_H);
    if (!back || !shown) return 2;
    memcpy(back, (void *) SCREEN, PIC); memset(shown, 0, FOS_W * FOS_H);
    fos_ui_init();
    if (!(b = whole("A:/ML/DATA/" FOS_FONT_FILE, &n)) || !fos_fonts_load(b, n)) { fos_port_log("falta FOSFONT.BIN"); log_out(); return 3; }
    if (!(b = whole("A:/ML/DATA/" FOS_FILM_FILE, &n)) || !fos_films_load(b, n)) fos_port_log("falta FOSFILMS.BIN: solo los carretes de fabrica");
    int fd; snprintf(m, sizeof(m), "%c:\\MFSET.DAT", drive);
    if ((fd = fw_open(m, 0, 0)) >= 0) { fos_port_read((void *) (fd + 1), &kept, sizeof(kept)); fw_close(fd); }
    if (kept.magic != KEPT_MAGIC || kept.size != (int) sizeof(kept) || kept.roll.film < 0 || kept.roll.film >= fos_nfilms)
    {
        memset(&kept, 0, sizeof(kept)); kept.magic = KEPT_MAGIC; kept.size = (int) sizeof(kept);
        kept.set[FS_LENS_WIDE] = 6; kept.set[FS_FSTOP] = 10; kept.set[FS_SIZE] = FOS_SIZE_S;
    }
    /* below the camera's own tasks, so that the one that reads the buttons is never kept waiting */
    int pri = own_pri(), lowered = pri > 0 && pri < 0x16 && !set_pri(0x16);
    snprintf(m, sizeof(m), "prioridad %d, %s", pri, lowered ? "baja a 22" : "igual"); fos_port_log(m);
    fos_star_hold = 1; fos_ui_lang(); fos_port_palette();
    for (unsigned *p = (unsigned *) SCREEN, *e = p + 640 * 480 / 4; p < e; p++) *p = 0;
    for (unsigned *p = (unsigned *) (SCREEN + 0x4B000u), *e = p + 640 * 480 / 4; p < e; p++) *p = 0x80808080u;
    snprintf(m, sizeof(m), "%d carretes, idioma %s", fos_nfilms, fos_lang_code(fos_lang_now())); fos_port_log(m); log_out();
    drop_keys(); held = 0; { int got; unsigned t = fw_ms(); while ((held = next_key(&got, 0)) && held != KEY_STOP && fw_ms() - t < 2000) rest(10); if (held) held = 0; }
    int r = 0;
    if (!kept.key[4]) { if (!learn()) { r = 4; fos_port_log("faltan botones"); memset(kept.key, 0, sizeof(kept.key)); } else kept_new = 1; }
    if (!r && !stop) { last_key = fw_ms(); sidecars(); }
    if (!r && !stop) { last_key = fw_ms(); fos_ui_run(FOS_OPEN_SHELF); }
    if (kept_new && kept.key[4]) save("MFSET.DAT", &kept, sizeof(kept));
    if (!r && !stop) { last_key = fw_ms(); ahead(); }
    memcpy((void *) SCREEN, back, PIC); show(); if (lowered) set_pri(pri);
    { unsigned t = fw_ms(); int got; while (next_key(&got, 0) && fw_ms() - t < 1500) rest(10); } drop_keys();       /* none of ours is left for the menu */
    snprintf(m, sizeof(m), "termina, memoria %d KB", peak / 1024); fos_port_log(m); log_out();
    return r;
}
