//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <openssl/aes.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 16
#define IV_SIZE 16
#define MAX_SIZE 1024

void generate_random_key(unsigned char* key) {
    unsigned int i;
    for(i=0; i<KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void generate_random_iv(unsigned char* iv) {
    unsigned int i;
    for(i=0; i<IV_SIZE; i++) {
        iv[i] = rand() % 256;
    }
}

void aes_encrypt(unsigned char* plaintext, unsigned char* key, unsigned char* iv, unsigned char* ciphertext) {
    AES_KEY aes_key;
    int i, j;
    unsigned char buffer[MAX_SIZE];
    int block_size = strlen(plaintext);
    int padding_size = (BLOCK_SIZE - block_size % BLOCK_SIZE) % BLOCK_SIZE;
    unsigned char pad = padding_size;

    AES_set_encrypt_key(key, 128, &aes_key);
    memset(buffer, pad, padding_size);
    strcat(buffer, plaintext);

    for(i=0; i<block_size; i+=BLOCK_SIZE) {
        AES_encrypt(buffer+i, ciphertext+i, &aes_key);
    }
}

void aes_decrypt(unsigned char* ciphertext, unsigned char* key, unsigned char* iv, unsigned char* plaintext) {
    AES_KEY aes_key;
    int i, j;
    unsigned char buffer[MAX_SIZE];
    int block_size = strlen(ciphertext);
    int padding_size = (BLOCK_SIZE - block_size % BLOCK_SIZE) % BLOCK_SIZE;
    unsigned char pad = padding_size;

    AES_set_decrypt_key(key, 128, &aes_key);
    memset(buffer, pad, padding_size);
    strcat(buffer, ciphertext);

    for(i=0; i<block_size; i+=BLOCK_SIZE) {
        AES_decrypt(buffer+i, plaintext+i, &aes_key);
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    unsigned char iv[IV_SIZE];
    unsigned char plaintext[MAX_SIZE];
    unsigned char ciphertext[MAX_SIZE];
    int i;

    srand(time(NULL));
    generate_random_key(key);
    generate_random_iv(iv);

    strcpy(plaintext, "Hello, world!");
    aes_encrypt(plaintext, key, iv, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: ");
    for(i=0; i<strlen(ciphertext); i++) {
        printf("%02X", ciphertext[i]);
    }
    printf("\n");

    aes_decrypt(ciphertext, key, iv, plaintext);

    printf("Decrypted text: %s\n", plaintext);

    return 0;
}