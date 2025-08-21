//Falcon-180B DATASET v1.0 Category: Encryption ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_KEY_SIZE 16
#define MAX_BLOCK_SIZE 256
#define MAX_ENCRYPTED_SIZE (MAX_BLOCK_SIZE + 1)

typedef struct {
    int key[MAX_KEY_SIZE];
    int size;
} BlockCipher;

void generate_key(BlockCipher* cipher, int key_size) {
    for (int i = 0; i < key_size; i++) {
        cipher->key[i] = rand() % 256;
    }
    cipher->size = key_size;
}

void encrypt(BlockCipher* cipher, char* plaintext, int plaintext_size, char* ciphertext) {
    for (int i = 0; i < plaintext_size; i++) {
        ciphertext[i] = plaintext[i] ^ cipher->key[i % cipher->size];
    }
}

void decrypt(BlockCipher* cipher, char* ciphertext, int ciphertext_size, char* plaintext) {
    for (int i = 0; i < ciphertext_size; i++) {
        plaintext[i] = ciphertext[i] ^ cipher->key[i % cipher->size];
    }
}

int main() {
    BlockCipher cipher;
    generate_key(&cipher, MAX_KEY_SIZE);

    char plaintext[MAX_BLOCK_SIZE] = "Hello, world! ";
    char ciphertext[MAX_ENCRYPTED_SIZE];
    encrypt(&cipher, plaintext, strlen(plaintext), ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    char decrypted_text[MAX_BLOCK_SIZE];
    decrypt(&cipher, ciphertext, strlen(ciphertext), decrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}