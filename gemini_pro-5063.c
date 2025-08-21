//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

typedef unsigned char byte;

byte key[] = {0x12, 0x34, 0x56, 0x78, 0x90, 0xab, 0xcd, 0xef};

void encrypt(byte *data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        data[i] ^= key[i % 8];
    }
}

void decrypt(byte *data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        data[i] ^= key[i % 8];
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "rb+");
    if (!f) {
        perror("fopen");
        return 1;
    }

    fseek(f, 0, SEEK_END);
    size_t len = ftell(f);
    fseek(f, 0, SEEK_SET);

    byte *data = malloc(len);
    if (!data) {
        perror("malloc");
        fclose(f);
        return 1;
    }

    fread(data, 1, len, f);
    encrypt(data, len);
    fseek(f, 0, SEEK_SET);
    fwrite(data, 1, len, f);

    fclose(f);
    free(data);

    return 0;
}