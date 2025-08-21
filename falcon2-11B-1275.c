//Falcon2-11B DATASET v1.0 Category: Cryptographic hash function ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef unsigned char byte;

typedef struct {
    int size;
    byte hash[64];
} Hash;

int main(int argc, char *argv[]) {
    Hash h;
    if (argc < 2) {
        fprintf(stderr, "usage: %s <input_file>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        exit(1);
    }

    int file_size = 0;
    byte buffer[1024];

    while (fread(buffer, 1, sizeof(buffer), file) > 0) {
        file_size += sizeof(buffer);
        hash_file(buffer, file_size, h.hash);
    }

    fclose(file);

    printf("File size: %d bytes\n", file_size);
    printf("Hash: ");
    for (int i = 0; i < h.size; i++) {
        printf("%02x", h.hash[i]);
    }
    printf("\n");

    return 0;
}

void hash_file(byte *buffer, int buffer_size, byte *hash) {
    int i;
    for (i = 0; i < buffer_size; i++) {
        hash[i % 64] += buffer[i];
    }

    for (i = 0; i < 64; i++) {
        hash[i] = hash[i] % 256;
    }
}