//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

// Generate a random key
void generate_key(unsigned char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = (unsigned char)rand() % 256;
    }
}

// Encrypt a message
void encrypt(unsigned char *message, unsigned char *key) {
    int i, j;
    unsigned char temp[BLOCK_SIZE];
    for (i = 0; i < strlen(message); i += BLOCK_SIZE) {
        j = i + BLOCK_SIZE - 1;
        if (j > strlen(message)) {
            j = strlen(message);
        }
        memcpy(temp, message + i, j - i);
        for (int k = 0; k < BLOCK_SIZE; k++) {
            temp[k] = (temp[k] + key[k]) % 256;
        }
        memcpy(message + i, temp, j - i);
    }
}

// Decrypt a message
void decrypt(unsigned char *message, unsigned char *key) {
    int i, j;
    unsigned char temp[BLOCK_SIZE];
    for (i = 0; i < strlen(message); i += BLOCK_SIZE) {
        j = i + BLOCK_SIZE - 1;
        if (j > strlen(message)) {
            j = strlen(message);
        }
        memcpy(temp, message + i, j - i);
        for (int k = 0; k < BLOCK_SIZE; k++) {
            temp[k] = (temp[k] - key[k]) % 256;
        }
        memcpy(message + i, temp, j - i);
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    generate_key(key);
    unsigned char message[] = "The quick brown fox jumps over the lazy dog";
    encrypt(message, key);
    decrypt(message, key);
    printf("%s\n", message);
    return 0;
}