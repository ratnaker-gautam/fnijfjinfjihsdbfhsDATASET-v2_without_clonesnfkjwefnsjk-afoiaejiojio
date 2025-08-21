//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024

typedef struct {
    unsigned char buf[BUF_SIZE];
    size_t pos;
} compress_buf;

void compress(compress_buf *cb, unsigned char *in, size_t len) {
    unsigned char last = 0;
    size_t i, j;

    cb->pos = 0;

    for (i = 0; i < len; i++) {
        if (cb->pos >= BUF_SIZE) {
            fwrite(cb->buf, 1, BUF_SIZE, stdout);
            cb->pos = 0;
        }

        if (last == in[i]) {
            cb->buf[cb->pos++] = in[i];
            continue;
        }

        if (cb->pos > 0) {
            cb->buf[cb->pos++] = in[i];
            fwrite(cb->buf, cb->pos, 1, stdout);
            cb->pos = 0;
        }

        cb->buf[cb->pos++] = in[i];
        last = in[i];
    }

    if (cb->pos > 0)
        fwrite(cb->buf, cb->pos, 1, stdout);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        puts("Usage: compress <file>");
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    compress_buf cb;
    unsigned char in[BUF_SIZE];
    size_t len;

    while ((len = fread(in, 1, BUF_SIZE, fp)) > 0) {
        compress(&cb, in, len);
    }

    fclose(fp);

    compress(&cb, 0, 0);

    return 0;
}