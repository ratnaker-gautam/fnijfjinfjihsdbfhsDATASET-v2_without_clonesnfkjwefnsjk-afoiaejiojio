//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_LENGTH 32  // Length of the key in bytes

// Function to generate a random key
void generate_key(unsigned char *key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 256;
    }
}

// Function to encrypt a message using the XOR cipher
void encrypt_message(unsigned char *message, unsigned char *key, int message_length) {
    for (int i = 0; i < message_length; i++) {
        message[i] ^= key[i % KEY_LENGTH];
    }
}

// Function to decrypt a message using the XOR cipher
void decrypt_message(unsigned char *message, unsigned char *key, int message_length) {
    for (int i = 0; i < message_length; i++) {
        message[i] ^= key[i % KEY_LENGTH];
    }
}

int main() {
    // Generate a random key
    unsigned char key[KEY_LENGTH];
    generate_key(key);

    // Get the message to be encrypted
    char message[1024];
    printf("Enter the message to be encrypted: ");
    fgets(message, sizeof(message), stdin);

    // Encrypt the message
    int message_length = strlen(message);
    encrypt_message((unsigned char *)message, key, message_length);

    // Print the encrypted message
    printf("Encrypted message: %s", message);

    // Decrypt the message
    decrypt_message((unsigned char *)message, key, message_length);

    // Print the decrypted message
    printf("Decrypted message: %s", message);

    return 0;
}