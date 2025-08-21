//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void generate_random_bytes(char *buffer, int size) {
    int i;
    for (i = 0; i < size; i++) {
        buffer[i] = rand() % 256;
    }
}

void encrypt(char *key, char *plaintext, char *ciphertext) {
    int i, j;
    for (i = 0, j = 0; i < strlen(plaintext); i += BLOCK_SIZE, j += BLOCK_SIZE) {
        char block[BLOCK_SIZE + 1] = { 0 };
        strncat(block, plaintext + i, BLOCK_SIZE);
        int key_index = 0;
        for (int k = 0; k < BLOCK_SIZE; k++) {
            block[k] = block[k] ^ key[key_index];
            key_index = (key_index + 1) % KEY_SIZE;
        }
        strncat(ciphertext, block, BLOCK_SIZE);
    }
}

void decrypt(char *key, char *ciphertext, char *plaintext) {
    int i, j;
    for (i = 0, j = 0; i < strlen(ciphertext); i += BLOCK_SIZE, j += BLOCK_SIZE) {
        char block[BLOCK_SIZE + 1] = { 0 };
        strncat(block, ciphertext + i, BLOCK_SIZE);
        int key_index = 0;
        for (int k = 0; k < BLOCK_SIZE; k++) {
            block[k] = block[k] ^ key[key_index];
            key_index = (key_index + 1) % KEY_SIZE;
        }
        strncat(plaintext, block, BLOCK_SIZE);
    }
}

int main() {
    srand(time(NULL));
    char key[KEY_SIZE];
    generate_key(key);
    char plaintext[100] = "This is a secret message.";
    char ciphertext[100] = { 0 };
    encrypt(key, plaintext, ciphertext);
    char decrypted_text[100] = { 0 };
    decrypt(key, ciphertext, decrypted_text);
    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);
    printf("Decrypted text: %s\n", decrypted_text);
    return 0;
}