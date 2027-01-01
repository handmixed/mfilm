/* The XMP beside each NEF: the loaded film's settings, copied as they are from MFXMP.BIN.
 * A NEF is only listed, never opened. A photo that already has an XMP is left alone. */
#define fw_opendir  ((int (*)(const char *, int *)) 0x0016E77A)     /* 0 fine */
#define fw_readdir  ((int (*)(int, void *)) 0x0016E7E6)             /* 0: got one */
#define fw_closedir ((int (*)(int)) 0x0016E81A)
#define SC_MAX 6000
struct sc_photo { char dir[9], name[9]; };
static struct sc_photo *sc_p; static int sc_n, sc_nef, sc_xmp;
/* the last photo on the card, of any kind the camera numbers (it skips the names of any other kind) */
static struct sc_photo sc_last; static int sc_key;
/* the firmware opens "A:\\DCIM"; a folder inside it is tried both ways */
static int sc_open(char *p, int *h)
{
    int r = fw_opendir(p, h); if (!r) return 0;
    strcat(p, "\\"); return fw_opendir(p, h) ? r : 0;
}
/* one entry: its 8.3 name, whether a folder, its size */
static union { char name[0x400]; unsigned align; } sc_rec;
static int sc_next(int h, int *folder, unsigned *size)
{
    memset(&sc_rec, 0, sizeof(sc_rec));
    if (fw_readdir(h, &sc_rec)) return 0;
    sc_rec.name[13] = 0; *folder = sc_rec.name[0x20E] & 0x10; *size = *(unsigned *) (sc_rec.name + 0x214); return 1;
}
static int sc_ext(const char *n, const char *e)
{
    int l = (int) strlen(n); if (l != 12 || n[8] != '.') return 0;
    for (int i = 0; i < 3; i++) if ((n[9 + i] & ~0x20) != e[i]) return 0;
    return 1;
}
static int sc_num(const char *s, int n) { int v = 0; while (n--) { if (*s < '0' || *s > '9') return -1; v = v * 10 + *s++ - '0'; } return v; }
static int sc_find(void)
{
    char dirs[64][9], (*x)[8], p[40], m[120]; int nd = 0, h = 0, folder, r; unsigned size;
    sc_n = sc_nef = sc_xmp = 0; sc_key = -1;
    snprintf(p, sizeof(p), "%c:\\DCIM", drive);
    if ((r = sc_open(p, &h))) { snprintf(m, sizeof(m), "DCIM no abre %08X", (unsigned) r); fos_port_log(m); return -1; }
    for (int i = 0; i < 2000 && nd < 64 && sc_next(h, &folder, &size); i++)
    {
        const char *n = sc_rec.name;
        if (i < 8) { snprintf(m, sizeof(m), "DCIM: %s %02X", n, (unsigned char) sc_rec.name[0x20E]); fos_port_log(m); }
        if (folder && strlen(n) == 8 && n[0] >= '1' && n[0] <= '9' && n[1] >= '0' && n[1] <= '9' && n[2] >= '0' && n[2] <= '9') strcpy(dirs[nd++], n);
    }
    fw_closedir(h);
    if (!(x = fos_port_alloc(SC_MAX * 8))) return -1;
    for (int d = 0; d < nd; d++)
    {
        int first = sc_n, nx = 0, all = 0;
        snprintf(p, sizeof(p), "%c:\\DCIM\\%s", drive, dirs[d]);
        if ((r = sc_open(p, &h))) { snprintf(m, sizeof(m), "%s no abre %08X", dirs[d], (unsigned) r); fos_port_log(m); continue; }
        while (all < 20000 && sc_next(h, &folder, &size))
        {
            const char *n = sc_rec.name; all++;
            if (all < 5) { snprintf(m, sizeof(m), "%s: %s %02X %u", dirs[d], n, (unsigned char) n[0x20E], size); fos_port_log(m); }
            if (folder) continue;
            if ((sc_ext(n, "NEF") || sc_ext(n, "JPG") || sc_ext(n, "TIF") || sc_ext(n, "MOV")) && sc_num(n + 4, 4) >= 0)
            {
                int k = sc_num(dirs[d], 3) * 10000 + sc_num(n + 4, 4);
                if (k > sc_key) { sc_key = k; strcpy(sc_last.dir, dirs[d]); memcpy(sc_last.name, n, 8); sc_last.name[8] = 0; }
            }
            if (sc_ext(n, "NEF"))
            {
                sc_nef++;
                if (sc_n < SC_MAX) { struct sc_photo *q = &sc_p[sc_n++]; strcpy(q->dir, dirs[d]); memcpy(q->name, n, 8); q->name[8] = 0; }
            }
            else if (sc_ext(n, "XMP") && size && nx < SC_MAX) memcpy(x[nx++], n, 8);       /* an empty one is a copy cut short */
        }
        fw_closedir(h); sc_xmp += nx;
        int keep = first;
        for (int i = first; i < sc_n; i++)
        {
            int j = 0; while (j < nx && memcmp(x[j], sc_p[i].name, 8)) j++;
            if (j == nx) { if (keep != i) sc_p[keep] = sc_p[i]; keep++; }
        }
        sc_n = keep;
        snprintf(m, sizeof(m), "%s: %d entradas, %d XMP", dirs[d], all, nx); fos_port_log(m);
    }
    fos_port_free(x);
    snprintf(m, sizeof(m), "%d NEF, %d sin XMP", sc_nef, sc_n); fos_port_log(m);
    return sc_n;
}
static struct fos_canvas sc_c;
static void sc_say(const char *big, const char *a, const char *b, int size)
{
    fos_fill(&sc_c, 0, 0, FOS_W, FOS_H, C_BG);
    fos_text_c(&sc_c, &fos_font_sm, 360, 110, "M-FILM  -  XMP", C_ACCENT, OPAQUE, 40);
    fos_text_c(&sc_c, size ? &fos_font_xl : &fos_font_sm, 360, 220, big, C_TEXT, OPAQUE, 0);
    fos_text_c(&sc_c, &fos_font_sm, 360, 290, a, C_TEXT2, OPAQUE, 0);
    fos_text_c(&sc_c, &fos_font_sm, 360, 380, b, C_TEXT, OPAQUE, 0);
    fos_port_present(sc_c.px, FOS_W, 0, FOS_H);
}
/* 1 OK, 0 MENU or half a minute with neither */
static int sc_answer(int ms)
{
    unsigned t = fw_ms();
    while (!stop && fw_ms() - t < (unsigned) ms) { int k = fos_port_key(); if (k == FK_SET) return 1; if (k == FK_MENU) return 0; rest(10); }
    return 0;
}
static int sc_copy(const uint8_t *d, int n, const struct sc_photo *q)
{
    char p[48]; snprintf(p, sizeof(p), "%c:\\DCIM\\%s\\%s.XMP", drive, q->dir, q->name);
    int f = fw_create(p, 0); if (f < 0) return 0;
    int put = fos_port_write((void *) (f + 1), d, n), shut = fw_close(f);
    if (put == n && !shut) return 1;
    if ((f = fw_create(p, 0)) >= 0) fw_close(f);        /* leave nothing half written: empty counts as none */
    return 0;
}
static uint8_t *sc_load(int film, int *size)
{
    uint8_t *xmp = 0; void *f; unsigned head[2], e[8];
    f = fos_port_open("A:/ML/DATA/MFXMP.BIN", 0);
    if (!f) { fos_port_log("falta MFXMP.BIN"); return 0; }
    if (fos_port_read(f, head, 8) != 8 || head[0] != 0x4D465850u || film >= (int) head[1] || fos_port_seek(f, 8 + film * 32) ||
        fos_port_read(f, e, 32) != 32 || strncmp((char *) (e + 2), fos_films[film].key, 23) || e[1] < 1000 || e[1] > 400000 || fos_port_seek(f, (int) e[0]) ||
        !(xmp = fos_port_alloc((int) e[1])) || fos_port_read(f, xmp, (int) e[1]) != (int) e[1] || memcmp(xmp, "<?xpacket", 9) || memcmp(xmp + e[1] - 4, "\"?>\n", 4))
    { fos_port_close(f); fos_port_free(xmp); fos_port_log("MFXMP.BIN no vale para este carrete"); return 0; }
    fos_port_close(f); *size = (int) e[1]; return xmp;
}
static void sidecars(void)
{
    char m[120], a[120]; int film = kept.roll.film, size; uint8_t *xmp;
    if (!kept.roll.loaded) { fos_port_log("sin carrete: no hay XMP que crear"); return; }
    if (!(xmp = sc_load(film, &size))) return;
    uint8_t *px = fos_port_alloc(FOS_W * FOS_H); sc_p = fos_port_alloc(SC_MAX * (int) sizeof(*sc_p));
    if (!px || !sc_p) { fos_port_log("sin memoria para XMP"); goto out; }
    fos_canvas_init(&sc_c, px, FOS_W, FOS_W, FOS_H);
    sc_say(L("Buscando fotos", "Looking for photos"), "", "", 1);
    int n = sc_find(); log_out();
    if (n <= 0) goto out;
    snprintf(m, sizeof(m), n == 1 ? L("1 foto sin XMP", "1 photo without XMP") : L("%d fotos sin XMP", "%d photos without XMP"), n); snprintf(a, sizeof(a), L("Carrete: %s", "Film: %s"), fos_films[film].name);
    sc_say(m, a, L("OK: crear los XMP      MENU: ahora no", "OK: create the XMPs      MENU: not now"), 1);
    if (!sc_answer(30000)) { fos_port_log("XMP: ahora no"); goto out; }
    int done = 0, cut = 0; unsigned t = fw_ms(), drawn = 0;
    for (; done < n && !stop; done++)
    {
        if (!done || fw_ms() - drawn > 1500) { snprintf(m, sizeof(m), L("%d de %d", "%d of %d"), done + 1, n); sc_say(m, a, L("MENU: parar", "MENU: stop"), 1); drawn = fw_ms(); }
        for (int k; (k = fos_port_key()) != FK_NONE; ) if (k == FK_MENU) cut = 1;
        if (cut) break;
        if (!sc_copy(xmp, size, &sc_p[done])) { snprintf(m, sizeof(m), "no se pudo escribir %s\\%s.XMP", sc_p[done].dir, sc_p[done].name); fos_port_log(m); cut = 2; break; }
        last_key = fw_ms(); rest(1);
    }
    snprintf(m, sizeof(m), "XMP creados: %d de %d, %u ms%s", done, n, fw_ms() - t, cut == 1 ? ", parado" : cut ? ", FALLO" : ""); fos_port_log(m); log_out();
    snprintf(m, sizeof(m), L("%d XMP creados", "%d XMPs created"), done);
    sc_say(m, cut == 2 ? L("No se pudo escribir: puede que la tarjeta esté llena", "Could not write: the card may be full") : a, L("OK: seguir", "OK: continue"), 1); sc_answer(cut == 2 ? 10000 : 4000);
out:
    fos_port_free(sc_p); fos_port_free(px); fos_port_free(xmp); last_key = fw_ms();
}
/* The loaded film's XMP for the photos still to be taken: the camera gives them the numbers after the last one, and a
 * photo's XMP is already beside it when it is saved. Nothing of ours has to run while shooting.
 * Only names with no photo are written; those left from another film are replaced, as the range starts at the same photo. */
#define SC_AHEAD 36
static void ahead(void)
{
    char m[120], a[120]; int film = kept.roll.film, size; uint8_t *xmp;
    if (!kept.roll.loaded) { fos_port_log("sin carrete: nada que preparar"); return; }
    if (!(xmp = sc_load(film, &size))) return;
    uint8_t *px = fos_port_alloc(FOS_W * FOS_H); sc_p = fos_port_alloc(SC_MAX * (int) sizeof(*sc_p));
    if (!px || !sc_p) { fos_port_log("sin memoria para preparar"); goto out; }
    fos_canvas_init(&sc_c, px, FOS_W, FOS_W, FOS_H);
    snprintf(a, sizeof(a), L("Carrete: %s", "Film: %s"), fos_films[film].name);
    sc_say(L("Preparando el carrete", "Preparing the film"), a, "", 1);
    if (sc_find() < 0 || sc_key < 0)
    {
        fos_port_log("sin fotos en la tarjeta: no se sabe el numero siguiente"); log_out();
        sc_say(L("Falta una foto", "A photo is needed"), L("La tarjeta no tiene ninguna foto", "The card has no photos"), L("Haz una y vuelve a Guardar ajustes", "Take one and choose Save settings again"), 1); sc_answer(8000); goto out;
    }
    int from = sc_key % 10000 + 1, n = 10000 - from, done = 0, bad = 0; if (n > SC_AHEAD) n = SC_AHEAD;
    snprintf(m, sizeof(m), "ultima foto %s\\%s, preparar %d desde %04d", sc_last.dir, sc_last.name, n, from); fos_port_log(m); log_out();
    unsigned t = fw_ms(), drawn = 0; struct sc_photo q = sc_last;
    for (; done < n && !stop; done++)
    {
        if (!done || fw_ms() - drawn > 1500) { snprintf(m, sizeof(m), L("%d de %d", "%d of %d"), done + 1, n); sc_say(m, a, L("Espera, no apagues", "Wait, do not turn off"), 1); drawn = fw_ms(); }
        snprintf(m, sizeof(m), "%04d", from + done); memcpy(q.name + 4, m, 4);
        if (!sc_copy(xmp, size, &q)) { snprintf(m, sizeof(m), "no se pudo escribir %s\\%s.XMP", q.dir, q.name); fos_port_log(m); bad = 1; break; }
        drop_keys(); last_key = fw_ms(); rest(1);
    }
    snprintf(m, sizeof(m), "preparados: %d de %d, %u ms%s", done, n, fw_ms() - t, bad ? ", FALLO" : ""); fos_port_log(m); log_out();
    snprintf(m, sizeof(m), L("Listo para %d fotos", "Ready for %d photos"), done);
    sc_say(m, bad ? L("No cabe todo en la tarjeta", "The card has no room for all of it") : a, L("Apaga y enciende antes de disparar", "Turn off and on before shooting"), 1); sc_answer(8000);
out:
    fos_port_free(sc_p); fos_port_free(px); fos_port_free(xmp); last_key = fw_ms();
}
