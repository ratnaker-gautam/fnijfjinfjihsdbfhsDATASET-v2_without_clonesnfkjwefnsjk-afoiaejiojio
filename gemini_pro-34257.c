//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define BUF_SIZE 1024

uint32_t crc32_table[256];
uint32_t crc32(const void *buf, size_t size)
{
    const uint8_t *p = buf;
    uint32_t crc = 0xffffffff;

    while (size--) {
        crc = (crc >> 8) ^ crc32_table[(crc ^ *p++) & 0xff];
    }

    return crc ^ 0xffffffff;
}

void init_crc32_table()
{
    uint32_t i, j;
    uint32_t crc;

    for (i = 0; i < 256; i++) {
        crc = i;
        for (j = 0; j < 8; j++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xedb88320;
            } else {
                crc >>= 1;
            }
        }
        crc32_table[i] = crc;
    }
}

int main(int argc, char **argv)
{
    FILE *fp;
    uint8_t buf[BUF_SIZE];
    size_t size;
    uint32_t crc;

    init_crc32_table();

    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    while ((size = fread(buf, 1, BUF_SIZE, fp)) > 0) {
        crc = crc32(buf, size);
    }

    if (ferror(fp)) {
        perror("fread");
        exit(EXIT_FAILURE);
    }

    fclose(fp);

    printf("CRC32: %08x\n", crc);

    return EXIT_SUCCESS;
}