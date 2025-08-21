//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 32
#define MAX_BLOCK_SIZE 64

// XOR function
void xor_buffer(unsigned char *buffer, int size, unsigned char key) {
    for (int i = 0; i < size; i++) {
        buffer[i] ^= key;
    }
}

// Encryption function
void encrypt(unsigned char *buffer, int size, unsigned char key) {
    unsigned char xor_buffer[MAX_BLOCK_SIZE];
    int xor_buffer_size = size % MAX_BLOCK_SIZE;

    memcpy(xor_buffer, buffer, xor_buffer_size);
    xor_buffer[xor_buffer_size] = 0;  // add null terminator to last block

    for (int i = 0; i < size; i++) {
        xor_buffer[i % MAX_BLOCK_SIZE] ^= key;
    }

    memcpy(buffer, xor_buffer, size);
}

// Decryption function
void decrypt(unsigned char *buffer, int size, unsigned char key) {
    encrypt(buffer, size, key);
}

// Main function
int main() {
    unsigned char key[MAX_KEY_SIZE];
    printf("Enter encryption key (up to %d bytes): ", MAX_KEY_SIZE);
    if (fgets(key, MAX_KEY_SIZE, stdin) == NULL) {
        printf("Error: failed to read key\n");
        return 1;
    }
    key[strcspn(key, "\n")] = 0;  // remove newline character from key

    unsigned char buffer[MAX_BLOCK_SIZE];
    printf("Enter message to encrypt (up to %d bytes): ", MAX_BLOCK_SIZE);
    if (fgets(buffer, MAX_BLOCK_SIZE, stdin) == NULL) {
        printf("Error: failed to read message\n");
        return 1;
    }
    buffer[strcspn(buffer, "\n")] = 0;  // remove newline character from message

    encrypt(buffer, strlen(buffer), key);
    printf("Encrypted message: %s\n", buffer);

    return 0;
}