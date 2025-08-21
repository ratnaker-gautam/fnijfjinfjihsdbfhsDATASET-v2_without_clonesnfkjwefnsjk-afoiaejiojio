//Falcon-180B DATASET v1.0 Category: Encryption ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_KEY_SIZE 1024
#define MAX_BLOCK_SIZE 1024

// Function prototypes
void generate_key(char *key, int key_size);
void encrypt_block(char *block, int block_size, char *key);
void decrypt_block(char *block, int block_size, char *key);

int main() {
    char key[MAX_KEY_SIZE];
    char block[MAX_BLOCK_SIZE];
    int key_size, block_size;

    // Generate a random key
    generate_key(key, MAX_KEY_SIZE);
    printf("Key: %s\n", key);

    // Get input data
    printf("Enter data to encrypt: ");
    fgets(block, MAX_BLOCK_SIZE, stdin);
    block_size = strlen(block);

    // Encrypt the data
    encrypt_block(block, block_size, key);
    printf("Encrypted data: %s\n", block);

    // Decrypt the data
    decrypt_block(block, block_size, key);
    printf("Decrypted data: %s\n", block);

    return 0;
}

// Generates a random key of specified size
void generate_key(char *key, int key_size) {
    srand(time(NULL));
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 256;
    }
}

// Encrypts a block of data using the specified key
void encrypt_block(char *block, int block_size, char *key) {
    for (int i = 0; i < block_size; i++) {
        block[i] = block[i] ^ key[i % strlen(key)];
    }
}

// Decrypts a block of data using the specified key
void decrypt_block(char *block, int block_size, char *key) {
    for (int i = 0; i < block_size; i++) {
        block[i] = block[i] ^ key[i % strlen(key)];
    }
}