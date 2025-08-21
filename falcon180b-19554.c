//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char* key) {
    int i;
    for(i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[KEY_SIZE] = '\0';
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int i, j, k, n;
    char temp[BLOCK_SIZE];

    n = strlen(plaintext);
    for(i = 0, j = 0; i < n; i += BLOCK_SIZE, j += BLOCK_SIZE) {
        strncpy(temp, plaintext + i, BLOCK_SIZE);
        temp[BLOCK_SIZE - 1] = '\0';
        for(k = 0; k < BLOCK_SIZE; k++) {
            ciphertext[j + k] = temp[k] ^ key[k % KEY_SIZE];
        }
    }
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int i, j, k, n;
    char temp[BLOCK_SIZE];

    n = strlen(ciphertext);
    for(i = 0, j = 0; i < n; i += BLOCK_SIZE, j += BLOCK_SIZE) {
        strncpy(temp, ciphertext + i, BLOCK_SIZE);
        temp[BLOCK_SIZE - 1] = '\0';
        for(k = 0; k < BLOCK_SIZE; k++) {
            plaintext[j + k] = temp[k] ^ key[k % KEY_SIZE];
        }
    }
}

int main() {
    char plaintext[1000], ciphertext[1000], key[KEY_SIZE + 1];

    printf("Enter plaintext: ");
    fgets(plaintext, sizeof(plaintext), stdin);
    printf("Enter key: ");
    generate_key(key);
    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);
    decrypt(ciphertext, key, plaintext);
    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}