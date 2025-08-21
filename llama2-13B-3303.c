//LLAMA2-13B DATASET v1.0 Category: Modern Encryption ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

typedef struct {
    char key[KEY_SIZE];
    char block[BLOCK_SIZE];
} encrypt_data_t;

void init_key(encrypt_data_t *data);
void encrypt(encrypt_data_t *data, const char *plaintext);
void decrypt(encrypt_data_t *data, const char *ciphertext);

int main() {
    encrypt_data_t data;
    init_key(&data);

    char plaintext[] = "The quick brown fox jumps over the lazy dog";
    char ciphertext[BLOCK_SIZE];

    encrypt(&data, plaintext);
    printf("Encrypted message: %s\n", ciphertext);

    decrypt(&data, ciphertext);
    printf("Decrypted message: %s\n", plaintext);

    return 0;
}

void init_key(encrypt_data_t *data) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        data->key[i] = (char)((i % 2) ? 'a' : 'z' - 1);
    }
}

void encrypt(encrypt_data_t *data, const char *plaintext) {
    int i, j;
    for (i = 0; i < strlen(plaintext); i++) {
        char c = plaintext[i];
        for (j = 0; j < KEY_SIZE; j++) {
            data->block[j] = (char)((data->key[j] ^ c) & 0x7f);
        }
        for (j = 0; j < BLOCK_SIZE; j++) {
            data->block[j] = (char)((data->block[j] << 1) & 0x7f);
        }
    }
}

void decrypt(encrypt_data_t *data, const char *ciphertext) {
    int i, j;
    for (i = 0; i < strlen(ciphertext); i++) {
        char c = ciphertext[i];
        for (j = 0; j < KEY_SIZE; j++) {
            data->block[j] = (char)((data->block[j] ^ c) & 0x7f);
        }
        for (j = 0; j < BLOCK_SIZE; j++) {
            data->block[j] = (char)((data->block[j] >> 1) & 0x7f);
        }
    }
}