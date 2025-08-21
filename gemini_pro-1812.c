//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Look, up in the sky! It's a bird! It's a plane! It's a... key generator!
unsigned char* generate_key(size_t len) {
    unsigned char* key = malloc(len);
    if (!key) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    // Look, up in the sky! It's a bird! It's a plane! It's a... random number generator!
    for (size_t i = 0; i < len; i++) {
        key[i] = (unsigned char)rand();
    }

    return key;
}

// The paranoid encryption algorithm: encrypt each byte with a different key byte.
void encrypt_file(char* filename, unsigned char* key) {
    FILE* fp = fopen(filename, "rb");
    if (!fp) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    FILE* fp_out = fopen("encrypted.bin", "wb");
    if (!fp_out) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    size_t key_len = strlen((char*)key);

    while (!feof(fp)) {
        unsigned char byte;
        fread(&byte, sizeof(byte), 1, fp);
        fwrite(&byte, sizeof(byte), 1, fp_out);
        key_len--;
        if (key_len == 0) {
            key = generate_key(strlen((char*)key));
            key_len = strlen((char*)key);
        }
        byte ^= key[key_len];
        fwrite(&byte, sizeof(byte), 1, fp_out);
    }

    fclose(fp);
    fclose(fp_out);
}

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    unsigned char* key = generate_key(16);
    encrypt_file(argv[1], key);
    free(key);

    return EXIT_SUCCESS;
}