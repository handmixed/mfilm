/* First stage of the film shelf on the D610, in MFILM.BIN. Runs like the modules that
 * worked, in 0xDF... on the firmware's stack, and says in MFSTEP.TXT how far it gets.
 * It looks for memory nobody has used since power-on: 0x90100000-0x90AFFFFF, where the
 * processor may be quicker (MFUI2.BIN), or 0xD0100000-0xD0AFFFFF, which the camera has
 * already run M-Film's darkroom in (MFUI3.BIN). Whichever it uses is wiped after. */
#include "fw_d610_104.h"
#define U(a)   ((volatile unsigned *) (a))
#define BOUNCE 0xDF8A8580u          /* 32 KB at the end of the settings buffer: the card reads and writes here */
#define SIZE   0xA00000u
#define fw_ms  ((unsigned (*)(void)) 0x00040A38)
int run(unsigned entry, int drive, unsigned stack);
extern const unsigned loop_at[], loop_end[];
static int drive, len;
static char text[3000], name[20];
static const char *path(const char *s) { int i = 0; do name[i] = s[i]; while (s[i++]); name[0] = (char) drive; return name; }
static void str(const char *s) { while (*s && len < (int) sizeof text - 12) text[len++] = *s++; }
static void hex(unsigned v) { str(" "); for (int i = 28; i >= 0; i -= 4) text[len++] = "0123456789ABCDEF"[v >> i & 15]; }
static void save(void)
{
    int f, put; str("\r\n");
    if ((f = fw_create(path("?:\\MFSTEP.TXT"), 0)) >= 0) { fw_write(f, text, len, &put); fw_close(f); }
}
static int ask(unsigned at) { return ((int (*)(void)) at)(); }
/* stray bits only since power-on: in no 64 KB more than a hundredth */
static int blank(unsigned at)
{
    unsigned worst = 0;
    for (unsigned b = 0; b < SIZE; b += 0x10000)
    {
        unsigned n = 0; const volatile unsigned *m = U(at + b);
        for (int i = 0; i < 0x4000; i++) n += m[i] != 0xFFFFFFFFu;
        if (n > worst) worst = n;
    }
    hex(worst); return worst <= 160;
}
static void wipe(unsigned at, unsigned n) { for (unsigned i = 0; i < n; i += 4) U(at)[i / 4] = 0xFFFFFFFFu; }
static void evict(unsigned at) { for (unsigned i = 0x800000; i < 0x900000; i += 4) (void) U(at)[i / 4]; }
static unsigned speed(unsigned at)
{
    int n = (int) (loop_end - loop_at); for (int i = 0; i < n; i++) U(at)[i] = loop_at[i];
    evict(at); for (int i = 0; i < n; i++) if (U(at)[i] != loop_at[i]) return 0xFFFFFFFFu;
    unsigned t = fw_ms(); ((void (*)(int)) at)(500000); t = fw_ms() - t;
    wipe(at, (unsigned) n * 4); return t;
}
/* read past the cache, copied by the processor, read back once the cache holds other things */
static int load(const char *file, unsigned at)
{
    int f, got, all = 0, r = 0; unsigned sum = 0;
    str(file + 3);
    if ((f = fw_open(path(file), 0, 0)) < 0) { str(" no abre"); hex((unsigned) f); save(); return 0; }
    while (all < 0x100000)
    {
        got = 0; r = fw_read(f, (void *) BOUNCE, 0x8000, &got);
        if (r || got <= 0) break;
        for (int i = 0; i < (got + 3) / 4; i++) U(at + (unsigned) all)[i] = U(BOUNCE)[i];
        all += got; if (got < 0x8000) break;
    }
    fw_close(f); evict(at);
    for (int i = 3; i < all / 4; i++) sum = ((sum << 1) | (sum >> 31)) + U(at)[i];
    int ok = !r && all >= 20 && U(at)[0] == 0x4D464431u && U(at)[1] == (unsigned) all && U(at)[2] == sum;
    str(" lectura, bytes, suma:"); hex((unsigned) r); hex((unsigned) all); hex(sum); str(ok ? " bien" : " MAL"); save();
    return ok;
}
/* MFFAST.DAT holds 1 while the shelf runs in 0x9: still there the next time, it hung */
static int note(int what)
{
    int f, got = 0; unsigned *v = (unsigned *) BOUNCE; v[0] = 0;
    if (!what) { if ((f = fw_open(path("?:\\MFFAST.DAT"), 0, 0)) < 0) return 0; if (fw_read(f, v, 4, &got) || got != 4) v[0] = 0; fw_close(f); return v[0] == 1; }
    v[0] = (unsigned) what; if ((f = fw_create(path("?:\\MFFAST.DAT"), 0)) >= 0) { fw_write(f, v, 4, &got); fw_close(f); }
    return 0;
}
void first(int d)
{
    drive = d; len = 0;
    str("1 arranca, prueba 7"); save();
    int a = ask(0x1402B2), b = ask(0x1402E8), c = ask(0x46488A), e = ask(0x15A660);
    str("2 ocupada:"); hex((unsigned) a); hex((unsigned) b); hex((unsigned) c); hex((unsigned) e); save();
    if (a || b || c || !e) return;
    str("3 memoria usada, por zona:"); int okd = blank(0xD0100000u), ok9 = blank(0x90100000u); save();
    unsigned sd = okd ? speed(0xD0100000u) : 0xFFFFFFFFu, s9 = ok9 ? speed(0x90100000u) : 0xFFFFFFFFu;
    str("4 velocidad en 0xD y 0x9, ms:"); hex(sd); hex(s9); save();
    unsigned at = 0; int fast = note(0);
    str("fallo antes en 0x9:"); hex((unsigned) fast);
    if (ok9 && !fast && (!okd || s9 < sd)) {        /* the quicker one, unless it never came back from there */
        if (load("?:\\MFUI2.BIN", 0x90100000u)) at = 0x90100000u; else wipe(0x90100000u, 0x100000); }
    if (!at && okd) { if (load("?:\\MFUI3.BIN", 0xD0100000u)) at = 0xD0100000u; else wipe(0xD0100000u, 0x100000); }
    if (!at) { str("5 no puede empezar"); save(); return; }
    str("5 empieza en"); hex(at); save(); if (at == 0x90100000u) note(1);
    int r = run(at + 12, d, at + SIZE);
    wipe(at, SIZE); evict(at); if (at == 0x90100000u) note(2);
    str("6 vuelve"); hex((unsigned) r); save();
}
