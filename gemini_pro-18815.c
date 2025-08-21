//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 16

// Function to generate a random key
void generate_key(unsigned char *key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 256;
    }
}

// Function to encrypt a message using a key
void encrypt_message(unsigned char *message, int message_size, unsigned char *key, int key_size) {
    for (int i = 0; i < message_size; i++) {
        message[i] ^= key[i % key_size];
    }
}

// Function to decrypt a message using a key
void decrypt_message(unsigned char *message, int message_size, unsigned char *key, int key_size) {
    for (int i = 0; i < message_size; i++) {
        message[i] ^= key[i % key_size];
    }
}

// Function to print a message
void print_message(unsigned char *message, int message_size) {
    for (int i = 0; i < message_size; i++) {
        printf("%c", message[i]);
    }
    printf("\n");
}

int main() {
    // Generate a random key
    unsigned char key[MAX_KEY_SIZE];
    generate_key(key, MAX_KEY_SIZE);

    // Get the message from the user
    printf("Enter the message to encrypt: ");
    char message[1024];
    fgets(message, sizeof(message), stdin);

    // Encrypt the message
    int message_size = strlen(message);
    encrypt_message((unsigned char *)message, message_size, key, MAX_KEY_SIZE);

    // Print the encrypted message
    printf("Encrypted message: ");
    print_message((unsigned char *)message, message_size);

    // Decrypt the message
    decrypt_message((unsigned char *)message, message_size, key, MAX_KEY_SIZE);

    // Print the decrypted message
    printf("Decrypted message: ");
    print_message((unsigned char *)message, message_size);

    return 0;
}