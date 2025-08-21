//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

// Function to generate a random key
void generate_key(unsigned char key[KEY_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

// Function to encrypt the message using the key
void encrypt(unsigned char message[BLOCK_SIZE], unsigned char key[KEY_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        message[i] ^= key[i % KEY_SIZE];
    }
}

// Function to decrypt the message using the key
void decrypt(unsigned char message[BLOCK_SIZE], unsigned char key[KEY_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        message[i] ^= key[i % KEY_SIZE];
    }
}

// Function to display the message in hex format
void display_message(unsigned char message[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", message[i]);
    }
    printf("\n");
}

int main() {
    // Generate the key
    unsigned char key[KEY_SIZE];
    generate_key(key);

    // Encrypt the message using the key
    unsigned char message[BLOCK_SIZE] = { 0x41, 0x42, 0x43, 0x44 };
    encrypt(message, key);

    // Decrypt the message using the key
    decrypt(message, key);

    // Display the original message
    printf("Original message: ");
    display_message(message);

    // Display the encrypted message
    printf("Encrypted message: ");
    display_message(message);

    return 0;
}