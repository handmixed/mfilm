/* fos_nef: Nikon NEF frames for the darkroom (the D610's first).
 *
 * Part of fos_dev.c, which includes it once, after its file reading. A NEF
 * differs from a CR2 only up to the samples: another TIFF, another bit
 * packing, a curve behind the samples. From there on (scatter() and all that
 * follows) a Nikon frame is developed by the same code as a Canon's.
 *
 * What it reads: Nikon compressed RAW (TIFF compression 34713), 12 and 14
 * bits, lossless and lossy, in either byte order. The layout and the code
 * tables are as LibRaw's nikon_load_raw() / nikon_read_curve() have them.
 */

#define NEF_BITS    11                  /* the longest code */

struct nef
{
    int be;                             /* the file's byte order: 1 "MM" */
    int split;                          /* lossy: the row the second code table starts at, 0: none */
    int tree;                           /* the code table in use */
    int black;                          /* the maker note's black level */
    int vpred[2][2], hpred[2];
    int ncurve;                         /* values in curve[] */
    uint16_t *curve;                    /* the coded value -> the sample; 0: they are the same */
    uint16_t code[1 << NEF_BITS];       /* len << 8 | symbol; symbol: difference's bits | shift << 4 */
};

/* the counts of the codes of 1..16 bits, then their symbols */
static const uint8_t NEF_TREE[6][32] = {
    { 0,1,5,1,1,1,1,1,1,2,0,0,0,0,0,0, 5,4,3,6,2,7,1,0,8,9,11,10,12 },              /* 12 bits, lossy */
    { 0,1,5,1,1,1,1,1,1,2,0,0,0,0,0,0, 0x39,0x5a,0x38,0x27,0x16,5,4,3,2,1,0,11,12,12 },  /* after the split */
    { 0,1,4,2,3,1,2,0,0,0,0,0,0,0,0,0, 5,4,6,3,7,2,8,1,9,0,10,11,12 },              /* 12 bits, lossless */
    { 0,1,4,3,1,1,1,1,1,2,0,0,0,0,0,0, 5,6,4,7,8,3,9,2,1,0,10,11,12,13,14 },        /* 14 bits, lossy */
    { 0,1,5,1,1,1,1,1,1,1,2,0,0,0,0,0, 8,0x5c,0x4b,0x3a,0x29,7,6,5,4,3,2,1,0,13,14 },    /* after the split */
    { 0,1,4,2,2,3,1,2,0,0,0,0,0,0,0,0, 7,6,8,5,9,4,10,3,11,12,2,0,1,13,14 } };      /* 14 bits, lossless */

/* the D600's and D610's sensor (they share it): XYZ -> camera from LibRaw's
 * colordata.cpp, and where LibRaw has a D600's 14-bit samples end */
static const float XYZ_D610[3][3] = {
    { 0.8178f, -0.2245f, -0.0609f },
    { -0.4857f, 1.2394f, 0.2776f },
    { -0.1207f, 0.2086f, 0.7298f } };
#define NEF_WHITE_D610 0x3e07

static unsigned nef16(const struct nef *n, const uint8_t *p)
{
    return n->be ? (unsigned) (p[0] << 8 | p[1]) : (unsigned) u16le(p);
}
static unsigned nef32(const struct nef *n, const uint8_t *p)
{
    return n->be ? (unsigned) p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3] : u32le(p);
}

/* tag `tag` of the IFD at base + ifd: *at where in the file its value lies
 * (in the entry itself when it fits in 4 bytes), *cnt how many. 0: absent */
static int nef_tag(struct fos_dev *d, unsigned base, unsigned ifd, int tag, unsigned *at, unsigned *cnt, int *type)
{
    static const uint8_t SIZE[13] = { 0, 1, 1, 2, 4, 8, 1, 1, 2, 4, 8, 4, 8 };
    const struct nef *n = d->nef;
    uint8_t e[12];
    if (base > FILE_MAX || ifd > FILE_MAX - base || !read_at(d, base + ifd, e, 2)) return 0;
    const int entries = (int) nef16(n, e);
    for (int i = 0; i < entries && i < 400; i++)
    {
        const unsigned pos = base + ifd + 2 + 12 * i;
        if (!read_at(d, pos, e, 12)) return 0;
        if ((int) nef16(n, e) != tag) continue;
        const unsigned ty = nef16(n, e + 2), c = nef32(n, e + 4), off = nef32(n, e + 8);
        const unsigned sz = ty < 13 ? SIZE[ty] : 0;
        if (!sz || c > FILE_MAX / 8) return 0;
        *cnt = c; *type = (int) ty;
        if (sz * c <= 4) { *at = pos + 8; return 1; }
        if (off > FILE_MAX - base) return 0;
        *at = base + off;
        return 1;
    }
    return 0;
}

/* the first value of a SHORT or LONG tag, or none */
static unsigned nef_num(struct fos_dev *d, unsigned base, unsigned ifd, int tag, unsigned none)
{
    unsigned at, cnt;
    int type;
    uint8_t v[4];
    if (!nef_tag(d, base, ifd, tag, &at, &cnt, &type) || !cnt) return none;
    if (type == 3) return read_at(d, at, v, 2) ? nef16(d->nef, v) : none;
    if (type == 4 || type == 13) return read_at(d, at, v, 4) ? nef32(d->nef, v) : none;
    return none;
}

static void nef_code(struct nef *n, int tree)
{
    const uint8_t *count = NEF_TREE[tree], *sym = count + 16;
    unsigned at = 0;
    memset(n->code, 0, sizeof(n->code));
    for (int len = 1; len <= NEF_BITS; len++)
        for (int i = 0; i < count[len - 1]; i++, sym++)
            for (int j = 0; j < 1 << (NEF_BITS - len) && at < 1u << NEF_BITS; j++)
                n->code[at++] = (uint16_t) (len << 8 | *sym);
    n->tree = tree;
}

/* the maker note's linearization table (0x0096): the first predictions, and
 * for lossy frames the curve and the row the codes change at */
static int nef_table(struct fos_dev *d, unsigned at)
{
    struct nef *n = d->nef;
    uint8_t h[12];
    if (at > FILE_MAX - 8192 || !read_at(d, at, h, 2)) return fail(d, "can't read the NEF's curve");
    const int v0 = h[0], v1 = h[1];
    unsigned p = at + 2;
    if (v0 == 0x49 || v1 == 0x58) p += 2110;
    if (!read_at(d, p, h, 10)) return fail(d, "can't read the NEF's curve");
    for (int i = 0; i < 4; i++) n->vpred[i >> 1][i & 1] = (int) nef16(n, h + 2 * i);
    nef_code(n, (v0 == 0x46 ? 2 : 0) + (d->bits == 14 ? 3 : 0));
    if (v0 == 0x46) return 1;                       /* lossless: no curve */

    /* D7500, D850 and the like (0x44 0x40) are left out: not this sensor, and not tried */
    if (v0 == 0x44 && v1 == 0x40) return fail(d, "unsupported NEF compression");
    int size = (int) nef16(n, h + 8), full = 1 << d->bits, step = 1;
    if (size < 2 || size > 0x4001) return fail(d, "bad NEF curve");
    if (v0 == 0x44 && v1 == 0x20)
    {
        step = full / (size - 1);
        if (step < 1) return fail(d, "bad NEF curve");
        if (!read_at(d, at + 562, h, 2)) return fail(d, "can't read the NEF's curve");
        n->split = (int) nef16(n, h);
        n->ncurve = full;
    }
    else n->ncurve = size < full ? size : full;
    /* one more point than the curve: the last one's right neighbour */
    n->curve = fos_port_alloc((full + step + 1) * 2);
    uint8_t *raw = fos_port_alloc(size * 2);
    if (!n->curve || !raw) { fos_port_free(raw); return fail_mem(d, full * 2); }
    const int ok = read_at(d, p + 10, raw, size * 2);
    memset(n->curve, 0, (full + step + 1) * 2);
    for (int i = 0; ok && i < size && i * step <= full; i++) n->curve[i * step] = (uint16_t) nef16(n, raw + 2 * i);
    fos_port_free(raw);
    if (!ok) return fail(d, "can't read the NEF's curve");
    if (step > 1)
        for (int i = 0; i < full; i++)
        {
            const int r = i % step, a = i - r;
            if (r) n->curve[i] = (uint16_t) ((n->curve[a] * (step - r) + n->curve[a + step] * r) / step);
        }
    return 1;
}

/* a NEF, in place of parse_tiff() and parse_ljpeg() */
static int parse_nef(struct fos_dev *d, const uint8_t *h)
{
    struct nef *n = d->nef = fos_port_alloc(sizeof(*n));
    if (!n) return fail_mem(d, (int) sizeof(*n));
    memset(n, 0, sizeof(*n));
    n->be = h[0] == 'M';
    const unsigned ifd0 = nef32(n, h + 4);
    unsigned at, cnt;
    int type;
    char name[33];

    memset(name, 0, sizeof(name));
    if (!nef_tag(d, 0, ifd0, 0x010F, &at, &cnt, &type) || cnt < 5 || !read_at(d, at, name, 5) || memcmp(name, "NIKON", 5))
        return fail(d, "not a CR2 or NEF file");
    memset(name, 0, sizeof(name));
    if (nef_tag(d, 0, ifd0, 0x0110, &at, &cnt, &type) && cnt) read_at(d, at, name, (int) (cnt < 32 ? cnt : 32));
    /* another Nikon's colours would come out wrong: say so, rather than a print that is nearly right */
    if (strcmp(name, "NIKON D610") && strcmp(name, "NIKON D600")) return fail(d, "this Nikon is not supported yet");
    const unsigned o = nef_num(d, 0, ifd0, 0x0112, 1);
    d->orient = o >= 1 && o <= 8 ? (int) o : 1;

    /* the RAW is the widest of the pictures under IFD 0 that is in Nikon's compression */
    unsigned raw = 0, wide = 0;
    if (nef_tag(d, 0, ifd0, 0x014A, &at, &cnt, &type))
        for (unsigned i = 0; i < cnt && i < 8; i++)
        {
            uint8_t v[4];
            if (!read_at(d, at + 4 * i, v, 4)) break;
            const unsigned ifd = nef32(n, v), w = nef_num(d, 0, ifd, 0x0100, 0);
            if (nef_num(d, 0, ifd, 0x0103, 0) == 34713 && w > wide) { raw = ifd; wide = w; }
        }
    if (!raw) return fail(d, "no compressed RAW in this NEF");
    d->wide = (int) (wide <= RAW_MAX ? wide : 0);
    const unsigned high = nef_num(d, 0, raw, 0x0101, 0);
    d->high = (int) (high <= RAW_MAX ? high : 0);
    d->clrs = 1;
    d->bits = (int) nef_num(d, 0, raw, 0x0102, 0);
    if (d->bits != 12 && d->bits != 14) return fail(d, "unsupported NEF bit depth");

    /* the mosaic, from the sensor's first pixel */
    uint8_t cfa[4];
    if (!nef_tag(d, 0, raw, 0x828E, &at, &cnt, &type) || cnt != 4 || !read_at(d, at, cfa, 4)) return fail(d, "no mosaic in this NEF");
    if (!memcmp(cfa, "\0\1\1\2", 4)) d->rphase = 0;
    else if (!memcmp(cfa, "\1\2\0\1", 4)) d->rphase = 1;
    else return fail(d, "unsupported NEF mosaic");

    const unsigned off = nef_num(d, 0, raw, 0x0111, 0), len = nef_num(d, 0, raw, 0x0117, 0);
    if (!off || off > FILE_MAX) return fail(d, "no RAW in this NEF");

    /* the maker note: "Nikon\0" and its version, then a TIFF of its own */
    unsigned mn = 0;
    const unsigned exif = nef_num(d, 0, ifd0, 0x8769, 0);
    if (exif && nef_tag(d, 0, exif, 0x927C, &at, &cnt, &type)) mn = at;
    uint8_t m[18];
    if (!mn || !read_at(d, mn, m, 18) || memcmp(m, "Nikon", 6)) return fail(d, "no maker note in this NEF");
    const int file_be = n->be;
    n->be = m[10] == 'M';
    const unsigned base = mn + 10, mifd = nef32(n, m + 14);

    d->wb[0] = d->wb[1] = d->wb[2] = 0;
    if (nef_tag(d, base, mifd, 0x000C, &at, &cnt, &type) && type == 5 && cnt == 4)
    {
        uint8_t v[24];                  /* red, blue, green as fractions */
        if (read_at(d, at, v, 24))
        {
            float g[3];
            int ok = 1;
            for (int i = 0; i < 3; i++)
            {
                const unsigned den = nef32(n, v + 8 * i + 4);
                g[i] = den ? (float) nef32(n, v + 8 * i) / (float) den : 0;
                ok &= g[i] > 0.2f && g[i] < 16;
            }
            if (ok)
            {
                d->wb[0] = (int) (g[0] / g[2] * 1024 + 0.5f);
                d->wb[1] = 1024;
                d->wb[2] = (int) (g[1] / g[2] * 1024 + 0.5f);
            }
        }
    }
    /* four black levels of 14 bits, whatever the frame's */
    if (nef_tag(d, base, mifd, 0x003D, &at, &cnt, &type) && type == 3 && cnt == 4)
    {
        uint8_t v[8];
        if (read_at(d, at, v, 8))
        {
            unsigned s = 0;
            for (int i = 0; i < 4; i++) s += nef16(n, v + 2 * i);
            n->black = (int) (s / 4) >> (14 - d->bits);
        }
    }
    /* the picture on the sensor; without it, its middle, 32 columns and 6 rows in at most */
    d->crop_l = -1;
    if (nef_tag(d, base, mifd, 0x0045, &at, &cnt, &type) && type == 3 && cnt == 4)
    {
        uint8_t v[8];
        if (read_at(d, at, v, 8))
        {
            d->crop_l = (int) nef16(n, v); d->crop_t = (int) nef16(n, v + 2);
            d->crop_w = (int) nef16(n, v + 4); d->crop_h = (int) nef16(n, v + 6);
        }
    }
    if (d->crop_l < 0 || d->crop_w < 64 || d->crop_h < 64 || d->crop_l + d->crop_w > d->wide || d->crop_t + d->crop_h > d->high)
    {
        /* LibRaw drops a D610's last 46 columns; 6016 x 4016 is the picture Nikon names */
        d->crop_w = d->wide >= 6062 ? 6016 : d->wide - 46;
        d->crop_h = d->high >= 4016 ? 4016 : d->high;
        d->crop_l = ((d->wide - 46 - d->crop_w) / 2) & ~1;
        d->crop_t = ((d->high - d->crop_h) / 2) & ~1;
        if (d->crop_l < 0 || d->crop_w < 64) return fail(d, "unsupported RAW size");
    }

    if (!nef_tag(d, base, mifd, 0x0096, &at, &cnt, &type) && !nef_tag(d, base, mifd, 0x008C, &at, &cnt, &type))
        return fail(d, "no compression table in this NEF");
    if (nef_table(d, at) < 0) return -1;
    n->be = file_be;

    d->white = NEF_WHITE_D610 >> (14 - d->bits);
    d->xyz = XYZ_D610;
    d->slices[0] = 0;
    d->file_pos = (int) off;
    d->file_end = (int) (len && len <= FILE_MAX - off ? off + len : FILE_MAX);
    d->strip_off = d->file_pos; d->strip_end = d->file_end;
    return 1;
}

static void nef_free(struct fos_dev *d)
{
    if (d->nef) fos_port_free(d->nef->curve);
    fos_port_free(d->nef);
    d->nef = 0;
}

/* bits: at least 25 in bitbuf; a NEF's bytes are all data (no stuffing) */
#define NEF_FILL() \
    while (vbits <= 24) \
    { \
        if (bp >= be) { const int got = refill(d, bp, 0); bp = d->buf; be = bp + got; } \
        bitbuf = bitbuf << 8 | *bp++; \
        vbits += 8; \
    }

/* the next count samples of row d->sy, from column d->sx on: unpack() for a NEF */
static __attribute__((noinline)) void nef_unpack(struct fos_dev *d, uint16_t *out, int count)
{
    struct nef *n = d->nef;
    uint32_t bitbuf = d->bitbuf;
    int vbits = d->vbits, col = d->sx;
    const uint8_t *bp = d->bp, *be = d->be;
    if (!col && n->split && d->sy == n->split) nef_code(n, n->tree + 1);
    const int top = n->curve ? n->ncurve - 1 : (1 << d->bits) - 1;
    for (int i = 0; i < count; i++, col++)
    {
        NEF_FILL();
        const int e = n->code[(bitbuf >> (vbits - NEF_BITS)) & ((1 << NEF_BITS) - 1)];
        vbits -= e >> 8;
        const int len = e & 15, shl = (e >> 4) & 15;
        int diff = 0;
        if (len)
        {
            NEF_FILL();
            const int k = len - shl;
            vbits -= k;
            const int v = (int) ((bitbuf >> vbits) & ((1u << k) - 1));
            diff = ((v << 1) + 1) << shl >> 1;
            if (!(diff & 1 << (len - 1))) diff -= (1 << len) - !shl;
        }
        int *p = &n->hpred[col & 1];
        if (col < 2) *p = n->vpred[d->sy & 1][col] = (int16_t) (n->vpred[d->sy & 1][col] + diff);
        else *p = (int16_t) (*p + diff);
        const int v = *p < 0 ? 0 : *p > top ? top : *p;
        out[i] = n->curve ? n->curve[v] : (uint16_t) v;
    }
    d->bitbuf = bitbuf; d->vbits = vbits; d->bp = bp; d->be = be;
}
