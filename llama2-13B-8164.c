//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

typedef struct {
    char key[KEY_SIZE];
    char plaintext[BLOCK_SIZE];
} encryption_data_t;

void init_key(encryption_data_t *data) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        data->key[i] = (char)rand() % 26 + 'A';
    }
}

void encrypt(encryption_data_t *data) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        data->plaintext[i] = data->key[i % KEY_SIZE] ^ data->plaintext[i];
    }
}

void decrypt(encryption_data_t *data) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        data->plaintext[i] = data->key[i % KEY_SIZE] ^ data->plaintext[i];
    }
}

int main() {
    encryption_data_t data;
    init_key(&data);
    char plaintext[] = "Hello, world!";
    char ciphertext[BLOCK_SIZE];

    encrypt(&data);
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ciphertext[i] = data.plaintext[i];
    }

    decrypt(&data);
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%c", data.plaintext[i]);
    }

    return 0;
}