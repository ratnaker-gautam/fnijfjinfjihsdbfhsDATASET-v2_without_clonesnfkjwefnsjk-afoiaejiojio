//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef uint32_t adler32;

#define BUF_SIZE 1024

void checksum_file(const char *filename);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    checksum_file(argv[1]);
    return 0;
}

void checksum_file(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    adler32 checksum = 1;

    if (!fp) {
        perror("Error opening file");
        return;
    }

    char buffer[BUF_SIZE];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, sizeof(char), BUF_SIZE, fp))) {
        for (size_t i = 0; i < bytes_read; ++i) {
            checksum = (checksum & 0xFFFFFFFF) + buffer[i];
            checksum = (checksum & 0xFFFFFFFF) + (checksum >> 16);
        }
    }

    if (feof(fp)) {
        if (ferror(fp)) {
            perror("Error reading file");
            fclose(fp);
            return;
        }
    }

    fclose(fp);

    printf("Checksum of '%s':\n", filename);
    printf("0x%08X%08X\n", (uint32_t)(checksum & 0xFFFFFFFF), (uint32_t)((checksum >> 16) & 0xFFFFFFFF));
}