//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8
#define ROUNDS 10

void generate_key(unsigned char* key) {
    time_t t;
    time(&t);
    srand(t);
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char* key, unsigned char* plaintext, unsigned char* ciphertext) {
    int i, j;
    unsigned char temp[BLOCK_SIZE];
    for (i = 0; i < strlen(plaintext) / BLOCK_SIZE; i++) {
        for (j = 0; j < BLOCK_SIZE; j++) {
            temp[j] = plaintext[i * BLOCK_SIZE + j];
        }
        for (j = 0; j < BLOCK_SIZE; j++) {
            ciphertext[i * BLOCK_SIZE + j] = temp[j] ^ key[i % KEY_SIZE];
        }
    }
}

void decrypt(unsigned char* key, unsigned char* ciphertext, unsigned char* plaintext) {
    int i, j;
    unsigned char temp[BLOCK_SIZE];
    for (i = 0; i < strlen(ciphertext) / BLOCK_SIZE; i++) {
        for (j = 0; j < BLOCK_SIZE; j++) {
            temp[j] = ciphertext[i * BLOCK_SIZE + j];
        }
        for (j = 0; j < BLOCK_SIZE; j++) {
            plaintext[i * BLOCK_SIZE + j] = temp[j] ^ key[i % KEY_SIZE];
        }
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    generate_key(key);

    unsigned char plaintext[100] = "This is a secret message.";
    unsigned char ciphertext[100];
    encrypt(key, plaintext, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    unsigned char decrypted_text[100];
    decrypt(key, ciphertext, decrypted_text);

    printf("Decrypted Text: %s\n", decrypted_text);

    return 0;
}