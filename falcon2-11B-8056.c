//Falcon2-11B DATASET v1.0 Category: Checksum Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ADLER32_INIT_VALUE 1
#define ADLER32_MASK 0xFFFF

int adler32(const unsigned char* data, int len, unsigned int adler) {
    int i;
    unsigned int a = ADLER32_INIT_VALUE;
    unsigned int b = ADLER32_INIT_VALUE;

    for (i = 0; i < len; ++i) {
        unsigned char c = data[i];
        a += c;
        b += a;
    }

    return (a << 16) + b;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return 2;
    }

    fseek(fp, 0, SEEK_END);
    int file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    unsigned char buffer[file_size + 1];
    memset(buffer, 0, sizeof(buffer));
    fread(buffer, 1, file_size, fp);
    buffer[file_size] = '\0';

    unsigned int adler = ADLER32_INIT_VALUE;
    unsigned int checksum = adler32(buffer, file_size, adler);

    printf("Checksum: %08X\n", checksum);

    fclose(fp);
    return 0;
}