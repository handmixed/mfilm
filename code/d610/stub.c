/* The only code that would live in the camera: called by "Save settings" in place
 * of the close() that ends it. It does that close, and then runs X:\MFILM.BIN if
 * the card has a complete one. Without that file the camera behaves as before.
 * The file goes in the buffer the settings were just saved from. Runs on one D610 since December 2026. */
#include "fw_d610_104.h"
#include "module.h"
int stub(int fd) {
    int ret = fw_close(fd), f, got = 0;
    volatile unsigned *m = (volatile unsigned *) MOD_AT;
    unsigned i, sum = 0;
    char p[16];
    static const char name[] = "?:\\MFILM.BIN";
    for (i = 0; i < sizeof name; i++) p[i] = name[i];
    p[0] = *(const char *) 0x9E3CAB1A;          /* the card the settings went to */
    f = fw_open(p, 0, 0);
    if (f < 0) return ret;
    i = fw_read(f, (void *) MOD_AT, MOD_MAX, &got);
    fw_close(f);
    if (i || got < 20 || m[0] != MOD_MAGIC || m[1] != (unsigned) got || (got & 3)) return ret;
    for (i = 3; i < (unsigned) got / 4; i++) sum = ((sum << 1) | (sum >> 31)) + m[i];
    if (sum == m[2]) ((void (*)(int)) (MOD_AT + 12))(p[0]);
    return ret;
}
