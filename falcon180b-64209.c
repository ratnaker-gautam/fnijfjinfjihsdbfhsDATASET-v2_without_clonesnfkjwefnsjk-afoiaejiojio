//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 32
#define MAX_BLOCK_SIZE 16
#define MAX_ROUNDS 1000

typedef struct {
    int key_size;
    int block_size;
    int rounds;
    char key[MAX_KEY_SIZE];
} encryption_params;

void generate_key(char* key, int key_size) {
    srand(time(NULL));
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_size] = '\0';
}

void encrypt_block(char* block, int block_size, char* key, int key_size, int rounds) {
    for (int i = 0; i < rounds; i++) {
        for (int j = 0; j < block_size; j++) {
            char c = block[j];
            int k = (i * (j + 1)) % key_size;
            char kc = key[k];
            block[j] = (c + kc - 'a' + 26) % 26 + 'a';
        }
    }
}

void decrypt_block(char* block, int block_size, char* key, int key_size, int rounds) {
    for (int i = 0; i < rounds; i++) {
        for (int j = 0; j < block_size; j++) {
            char c = block[j];
            int k = (i * (j + 1)) % key_size;
            char kc = key[k];
            block[j] = (c - kc + 26) % 26 + 'a';
        }
    }
}

int main() {
    encryption_params params;
    params.key_size = MAX_KEY_SIZE;
    params.block_size = MAX_BLOCK_SIZE;
    params.rounds = MAX_ROUNDS;
    generate_key(params.key, params.key_size);

    char plaintext[MAX_BLOCK_SIZE];
    printf("Enter plaintext: ");
    scanf("%s", plaintext);

    char ciphertext[MAX_BLOCK_SIZE];
    encrypt_block(plaintext, params.block_size, params.key, params.key_size, params.rounds);
    printf("Ciphertext: %s\n", ciphertext);

    char decrypted_text[MAX_BLOCK_SIZE];
    decrypt_block(ciphertext, params.block_size, params.key, params.key_size, params.rounds);
    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}