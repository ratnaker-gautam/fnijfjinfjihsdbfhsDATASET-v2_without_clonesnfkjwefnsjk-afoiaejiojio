//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 256
#define MAX_BLOCK_SIZE 1024

// Function to generate a random key of size key_size
void generate_key(unsigned char* key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 256;
    }
}

// Function to encrypt a block of data using the key
void encrypt(unsigned char* data, int data_size, unsigned char* key) {
    for (int i = 0; i < data_size; i++) {
        data[i] = data[i] ^ key[i % MAX_KEY_SIZE];
    }
}

// Function to decrypt a block of data using the key
void decrypt(unsigned char* data, int data_size, unsigned char* key) {
    for (int i = 0; i < data_size; i++) {
        data[i] = data[i] ^ key[i % MAX_KEY_SIZE];
    }
}

int main() {
    // Generate a random key
    unsigned char key[MAX_KEY_SIZE];
    generate_key(key, MAX_KEY_SIZE);

    // Generate some data to encrypt
    unsigned char data[MAX_BLOCK_SIZE];
    for (int i = 0; i < MAX_BLOCK_SIZE; i++) {
        data[i] = rand() % 256;
    }

    // Encrypt the data using the key
    encrypt(data, MAX_BLOCK_SIZE, key);

    // Print the encrypted data
    printf("Encrypted data:\n");
    for (int i = 0; i < MAX_BLOCK_SIZE; i++) {
        printf("%02X ", data[i]);
    }
    printf("\n");

    // Decrypt the data using the key
    decrypt(data, MAX_BLOCK_SIZE, key);

    // Print the decrypted data
    printf("Decrypted data:\n");
    for (int i = 0; i < MAX_BLOCK_SIZE; i++) {
        printf("%02X ", data[i]);
    }
    printf("\n");

    return 0;
}