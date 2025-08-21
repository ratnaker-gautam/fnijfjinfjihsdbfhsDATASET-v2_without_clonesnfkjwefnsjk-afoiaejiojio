//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUF_SIZE 1024

typedef struct {
    unsigned char buf[BUF_SIZE];
    size_t pos;
} CryptoStream;

void CrypticInit(CryptoStream* stream) {
    memset(stream, 0x0, sizeof(CryptoStream));
}

void CrypticWriteByte(CryptoStream* stream, unsigned char byte) {
    if (stream->pos >= BUF_SIZE) {
        fwrite(stream->buf, 1, BUF_SIZE, stdout);
        memset(stream->buf, 0, BUF_SIZE);
    }
    stream->buf[stream->pos++] = byte;
}

void CrypticCompress(unsigned char* input, size_t length, CryptoStream* stream) {
    size_t i, j, count = 0;
    unsigned char current, prev = 0;

    for (i = 0; i < length; ++i) {
        current = input[i];
        if (i > 0 && current == prev) {
            if (++count >= 3) {
                CrypticWriteByte(stream, count | 0x80);
                count = 0;
            }
        } else {
            CrypticWriteByte(stream, current);
            count = 0;
            prev = current;
        }
    }

    if (count > 0) {
        CrypticWriteByte(stream, count | 0x80);
    }
}

int main() {
    CryptoStream stream;
    CrypticInit(&stream);
    unsigned char input[] = {0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x03};
    size_t length = sizeof(input) / sizeof(unsigned char);

    CrypticCompress(input, length, &stream);

    fwrite(stream.buf, 1, stream.pos, stdout);

    return 0;
}