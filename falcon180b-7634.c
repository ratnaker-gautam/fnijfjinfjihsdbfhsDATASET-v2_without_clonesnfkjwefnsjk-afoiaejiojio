//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 64

void generate_key(unsigned char* key) {
    time_t now = time(NULL);
    srand(now);
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char* plaintext, int plaintext_len, unsigned char* key, unsigned char* ciphertext) {
    for (int i = 0; i < plaintext_len; i += BLOCK_SIZE) {
        int block_size = (i + BLOCK_SIZE > plaintext_len)? (plaintext_len - i) : BLOCK_SIZE;
        for (int j = 0; j < block_size; j++) {
            ciphertext[i + j] = plaintext[i + j] ^ key[j % KEY_SIZE];
        }
    }
}

void decrypt(unsigned char* ciphertext, int ciphertext_len, unsigned char* key, unsigned char* plaintext) {
    for (int i = 0; i < ciphertext_len; i += BLOCK_SIZE) {
        int block_size = (i + BLOCK_SIZE > ciphertext_len)? (ciphertext_len - i) : BLOCK_SIZE;
        for (int j = 0; j < block_size; j++) {
            plaintext[i + j] = ciphertext[i + j] ^ key[j % KEY_SIZE];
        }
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    generate_key(key);

    unsigned char plaintext[] = "This is a secret message!";
    int plaintext_len = strlen((char*)plaintext);

    unsigned char ciphertext[plaintext_len];
    encrypt(plaintext, plaintext_len, key, ciphertext);

    printf("Ciphertext: ");
    for (int i = 0; i < plaintext_len; i++) {
        printf("%02X ", ciphertext[i]);
    }
    printf("\n");

    unsigned char decrypted_text[plaintext_len];
    decrypt(ciphertext, plaintext_len, key, decrypted_text);

    printf("Decrypted text: %s\n", (char*)decrypted_text);

    return 0;
}