//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8
#define ROUNDS 16

void generate_key(unsigned char* key);
void encrypt(unsigned char* plaintext, unsigned char* key, unsigned char* ciphertext);
void decrypt(unsigned char* ciphertext, unsigned char* key, unsigned char* plaintext);

int main() {
    unsigned char key[KEY_SIZE];
    generate_key(key);
    
    unsigned char plaintext[BLOCK_SIZE] = "Hello, World! ";
    unsigned char ciphertext[BLOCK_SIZE] = {0};
    
    encrypt(plaintext, key, ciphertext);
    
    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");
    
    decrypt(ciphertext, key, plaintext);
    
    printf("Decrypted plaintext: %s\n", plaintext);
    
    return 0;
}

void generate_key(unsigned char* key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char* plaintext, unsigned char* key, unsigned char* ciphertext) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ciphertext[i] = plaintext[i] ^ key[i % KEY_SIZE];
    }
}

void decrypt(unsigned char* ciphertext, unsigned char* key, unsigned char* plaintext) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = ciphertext[i] ^ key[i % KEY_SIZE];
    }
}