//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define BUFSIZE 1024

typedef unsigned short uint16;
typedef unsigned char uint8;

uint16 checksum(uint8 *buf, size_t len) {
    uint16 sum = 0;

    for (size_t i = 0; i < len; i++) {
        sum += (uint8)buf[i];
    }

    while (sum >> 16) {
        sum = (sum >> 16) + (sum & 0xFFFF);
    }

    return sum;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    uint8 buf[BUFSIZE];
    size_t nr;

    uint16 sum = 0;

    while ((nr = fread(buf, 1, BUFSIZE, fp)) > 0) {
        sum = checksum(buf, nr);
    }

    if (ferror(fp)) {
        perror(argv[1]);
        fclose(fp);
        return EXIT_FAILURE;
    }

    fclose(fp);

    printf("Checksum: %04X\n", sum);

    return EXIT_SUCCESS;
}