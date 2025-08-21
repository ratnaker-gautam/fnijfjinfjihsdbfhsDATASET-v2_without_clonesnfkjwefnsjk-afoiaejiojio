//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16
#define ROUNDS 10

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char *key, char *plaintext, char *ciphertext) {
    int i, j, k;
    char state[BLOCK_SIZE];
    memset(state, 0, BLOCK_SIZE);

    for (i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        memcpy(state, plaintext + i, BLOCK_SIZE);
        for (j = 0; j < ROUNDS; j++) {
            for (k = 0; k < BLOCK_SIZE; k++) {
                state[k] = state[k] ^ key[j * BLOCK_SIZE + k];
            }
        }
        memcpy(ciphertext + i, state, BLOCK_SIZE);
    }
}

void decrypt(char *key, char *ciphertext, char *plaintext) {
    int i, j, k;
    char state[BLOCK_SIZE];
    memset(state, 0, BLOCK_SIZE);

    for (i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        memcpy(state, ciphertext + i, BLOCK_SIZE);
        for (j = ROUNDS - 1; j >= 0; j--) {
            for (k = 0; k < BLOCK_SIZE; k++) {
                state[k] = state[k] ^ key[j * BLOCK_SIZE + k];
            }
        }
        memcpy(plaintext + i, state, BLOCK_SIZE);
    }
}

int main() {
    char key[KEY_SIZE];
    generate_key(key);
    printf("Key: ");
    for (int i = 0; i < KEY_SIZE; i++) {
        printf("%02X", key[i]);
    }
    printf("\n");

    char plaintext[1000];
    printf("Enter plaintext: ");
    fgets(plaintext, sizeof(plaintext), stdin);
    int plaintext_len = strlen(plaintext);

    char ciphertext[1000];
    encrypt(key, plaintext, ciphertext);
    printf("Ciphertext: ");
    for (int i = 0; i < strlen(ciphertext); i++) {
        printf("%02X", ciphertext[i]);
    }
    printf("\n");

    char decrypted_text[1000];
    decrypt(key, ciphertext, decrypted_text);
    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}