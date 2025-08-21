//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY "This is a secret key"
#define CIPHER_BLOCK_SIZE 16

void encrypt_block(unsigned char *block, unsigned char *key);
void decrypt_block(unsigned char *block, unsigned char *key);
void print_block(unsigned char *block);

int main(int argc, char *argv[])
{
    if (argc != 3) {
        printf("Usage: %s <input file> <output file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        perror("fopen");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        perror("fopen");
        fclose(input_file);
        return 1;
    }

    unsigned char buffer[CIPHER_BLOCK_SIZE];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, CIPHER_BLOCK_SIZE, input_file)) == CIPHER_BLOCK_SIZE) {
        encrypt_block(buffer, KEY);
        fwrite(buffer, 1, CIPHER_BLOCK_SIZE, output_file);
    }

    if (bytes_read > 0) {
        unsigned char padding[CIPHER_BLOCK_SIZE - bytes_read];
        memset(padding, CIPHER_BLOCK_SIZE - bytes_read, CIPHER_BLOCK_SIZE - bytes_read);
        memcpy(buffer + bytes_read, padding, CIPHER_BLOCK_SIZE - bytes_read);
        encrypt_block(buffer, KEY);
        fwrite(buffer, 1, CIPHER_BLOCK_SIZE, output_file);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}

void encrypt_block(unsigned char *block, unsigned char *key)
{
    unsigned char subkey[16];
    memcpy(subkey, key, 16);

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 16; j++) {
            block[j] ^= subkey[j];
        }

        for (int j = 0; j < 16; j++) {
            subkey[j] = (subkey[j] << 1) | (subkey[j] >> 7);
        }
    }
}

void decrypt_block(unsigned char *block, unsigned char *key)
{
    unsigned char subkey[16];
    memcpy(subkey, key, 16);

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 16; j++) {
            subkey[j] = (subkey[j] >> 1) | (subkey[j] << 7);
        }

        for (int j = 0; j < 16; j++) {
            block[j] ^= subkey[j];
        }
    }
}

void print_block(unsigned char *block)
{
    for (int i = 0; i < 16; i++) {
        printf("%02x ", block[i]);
    }
    printf("\n");
}