//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 32
#define MAX_BLOCK_SIZE 16

typedef struct {
    unsigned char key[MAX_KEY_SIZE];
    unsigned char iv[MAX_BLOCK_SIZE];
    int key_size;
    int block_size;
} encryption_context;

void generate_key(unsigned char *key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 256;
    }
}

void generate_iv(unsigned char *iv, int block_size) {
    for (int i = 0; i < block_size; i++) {
        iv[i] = rand() % 256;
    }
}

void encrypt(unsigned char *input, int input_size, encryption_context *context) {
    for (int i = 0; i < input_size; i++) {
        input[i] ^= context->key[i % context->key_size];
    }
}

void decrypt(unsigned char *input, int input_size, encryption_context *context) {
    for (int i = 0; i < input_size; i++) {
        input[i] ^= context->key[i % context->key_size];
    }
}

int main() {
    srand(time(NULL));

    int key_size = MAX_KEY_SIZE;
    int block_size = MAX_BLOCK_SIZE;

    unsigned char key[MAX_KEY_SIZE];
    unsigned char iv[MAX_BLOCK_SIZE];

    generate_key(key, key_size);
    generate_iv(iv, block_size);

    encryption_context context = {
       .key = key,
       .iv = iv,
       .key_size = key_size,
       .block_size = block_size
    };

    unsigned char input[MAX_BLOCK_SIZE];
    unsigned char output[MAX_BLOCK_SIZE];

    for (int i = 0; i < block_size; i++) {
        input[i] = rand() % 256;
    }

    encrypt(input, block_size, &context);
    printf("Encrypted: ");
    for (int i = 0; i < block_size; i++) {
        printf("%02X ", input[i]);
    }
    printf("\n");

    decrypt(input, block_size, &context);
    printf("Decrypted: ");
    for (int i = 0; i < block_size; i++) {
        printf("%02X ", input[i]);
    }
    printf("\n");

    return 0;
}