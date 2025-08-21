//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 32
#define MAX_BLOCK_SIZE 16

// Function to encrypt data using a given key
void encrypt(unsigned char* data, int data_len, unsigned char* key) {
    int i, j;
    for (i = 0; i < data_len; i += MAX_BLOCK_SIZE) {
        int block_len = (data_len - i > MAX_BLOCK_SIZE)? MAX_BLOCK_SIZE : data_len - i;
        for (j = 0; j < block_len; j++) {
            data[i + j] ^= key[j % MAX_KEY_SIZE];
        }
    }
}

// Function to decrypt data using a given key
void decrypt(unsigned char* data, int data_len, unsigned char* key) {
    int i, j;
    for (i = 0; i < data_len; i += MAX_BLOCK_SIZE) {
        int block_len = (data_len - i > MAX_BLOCK_SIZE)? MAX_BLOCK_SIZE : data_len - i;
        for (j = 0; j < block_len; j++) {
            data[i + j] ^= key[j % MAX_KEY_SIZE];
        }
    }
}

// Function to generate a random key
void generate_key(unsigned char* key) {
    int i;
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

int main() {
    unsigned char data[MAX_BLOCK_SIZE + 1] = "Hello, world!";
    unsigned char key[MAX_KEY_SIZE + 1] = {0};

    // Generate a random key
    generate_key(key);

    // Encrypt the data using the key
    encrypt(data, strlen((char*)data), key);

    // Print the encrypted data
    printf("Encrypted data: %s\n", data);

    // Decrypt the data using the same key
    decrypt(data, strlen((char*)data), key);

    // Print the decrypted data
    printf("Decrypted data: %s\n", data);

    return 0;
}