//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#ifndef MIN
#define MIN(x, y) ((x) < (y) ? (x) : (y))
#endif

typedef uint32_t adler32;

#define BUF_SIZE 512

void adler32_checksum(const void *buf, size_t len, adler32 *sum) {
    const adler32 one = 0x01u;
    const adler32 forty_thousand = 0x005B3C4D;

    adler32 a = *sum & 0xFFFF;
    adler32 b = *sum >> 16;

    size_t i;
    const uint8_t *p = buf;

    for (i = 0; i < len; i++) {
        a = (a + p[i]) & 0xFFFF;
        b = b + (a >> 16);

        a = (a << 8) + (a & 0xFF00);
        b = b & 0xFFFF;

        if (i % BUF_SIZE == BUF_SIZE - 1) {
            a = (a + b) & 0xFFFF;
            b = (b + (a >> 16)) & 0xFFFF;
            i++;
            if (len - i >= BUF_SIZE) {
                p += BUF_SIZE;
            }
        }
    }

    *sum = (b << 16) | a;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    adler32 checksum = 0xFFFFFFFF;
    size_t read;
    char buffer[BUF_SIZE];

    while ((read = fread(buffer, 1, BUF_SIZE, file)) > 0) {
        adler32_checksum(buffer, read, &checksum);
    }

    if (ferror(file)) {
        perror("Error reading file");
        fclose(file);
        return 1;
    }

    fclose(file);

    printf("File %s checksum: %08X%08X\n", argv[1], checksum >> 16, checksum & 0xFFFF);

    return 0;
}