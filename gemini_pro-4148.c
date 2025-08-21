//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: irregular
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned char byte;

byte *compress(const byte *src, size_t srclen, size_t *dstlen) {
    byte *dst = malloc(srclen + srclen / 10 + 1);
    *dstlen = 0;
    byte *p = dst;

    for (size_t i = 0; i < srclen;) {
        byte c = src[i++];
        size_t j;
        for (j = i; j < srclen && src[j] == c; j++);
        if (j - i >= 3) {
            *p++ = c;
            *p++ = (byte)(j - i - 1);
        } else {
            while (i < j) {
                *p++ = src[i++];
            }
        }
    }

    *p = '\0';
    return dst;
}

byte *decompress(const byte *src, size_t srclen, size_t *dstlen) {
    byte *dst = malloc(srclen * 2 + 1);
    *dstlen = 0;
    byte *p = dst;

    while (*src) {
        byte c = *src++;
        byte n = 0;
        if (*src >= 128) {
            n = *src++ + 1;
            while (n--) {
                *p++ = c;
            }
        } else {
            *p++ = c;
        }
    }

    *p = '\0';
    return dst;
}

int main() {
    byte *src = "AAAABBBBBCCCCCCDDEEEEEEEEE";
    size_t srclen = strlen(src);
    size_t dstlen;
    byte *dst = compress(src, srclen, &dstlen);
    printf("Compressed: %s\n", dst);
    byte *decomp = decompress(dst, dstlen, &srclen);
    printf("Decompressed: %s\n", decomp);
    free(dst);
    free(decomp);
    return 0;
}