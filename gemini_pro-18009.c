//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: mind-bending
#define BYTE unsigned char
#define DWORD unsigned long
#define WORD unsigned short

typedef struct {
  BYTE *buf;
  DWORD len;
  DWORD maxlen;
} buffer;

DWORD lz77_compress(buffer *src, buffer *dst) {
  BYTE *src_p = src->buf;
  BYTE *src_end = src_p + src->len;
  BYTE *dst_p = dst->buf;
  DWORD wlen = 0, wstart = 0, slide = 0;
  BYTE flags;
  while (src_p < src_end) {
    if (wlen == 0) {
      flags = 0;
      if (slide == 0) {
        wlen = 1;
        goto done;
      }
      BYTE *match = src_p - slide;
      while (match >= src->buf && *match == *src_p) {
        match--;
        wlen++;
        wstart = match - src->buf;
        if (wlen == 127) goto done;
      }
      if (wlen > 1) {
        flags |= 0x80;
        slide = src_p - wstart;
        if (slide > 4095) slide = 4095;
        wlen--;
      } else {
        flags |= 0x40;
        wstart = 0;
        wlen = 1;
      }
    done:
      *dst_p++ = flags | wlen;
      if (flags & 0x80) {
        *dst_p++ = (BYTE)(wstart >> 8);
        *dst_p++ = (BYTE)wstart;
      }
      if (flags & 0x40) *dst_p++ = *src_p++;
      wlen = 0;
    } else {
      wlen--;
      *dst_p++ = *src_p++;
    }
  }
  dst->len = dst_p - dst->buf;
  return dst->len;
}

DWORD lz77_decompress(buffer *src, buffer *dst) {
  BYTE *src_p = src->buf;
  BYTE *src_end = src_p + src->len;
  BYTE *dst_p = dst->buf;
  DWORD slide = 0;
  while (src_p < src_end) {
    BYTE flags = *src_p++;
    DWORD wlen = flags & 0x1F;
    if (flags & 0x80) {
      WORD wstart = *src_p++ << 8;
      wstart |= *src_p++;
      slide = dst_p - (wstart + dst->buf);
      if (slide > 4095) slide = 4095;
    }
    if (flags & 0x40) {
      *dst_p++ = *src_p++;
      wlen = 1;
    }
    while (wlen--) *dst_p++ = *(dst_p - slide);
  }
  dst->len = dst_p - dst->buf;
  return dst->len;
}

int main() {
  buffer src, dst;
  src.buf = "Hello, World!";
  src.len = strlen(src.buf);
  src.maxlen = src.len * 2;
  dst.buf = malloc(src.maxlen);
  dst.len = 0;
  dst.maxlen = src.maxlen;
  lz77_compress(&src, &dst);
  lz77_decompress(&dst, &src);
  printf("%s", src.buf);
  free(dst.buf);
  return 0;
}