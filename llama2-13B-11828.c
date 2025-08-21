//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

// Global variables
char key[KEY_SIZE];
char message[1024];
char encrypted_message[1024];

void init_key();
void encrypt();
void decrypt();

int main() {
    srand(time(NULL));

    // Initialize the key
    init_key();

    // Get the message from the user
    printf("Enter a message (max 1024 characters): ");
    fgets(message, 1024, stdin);

    // Encrypt the message
    encrypt();

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt the message
    decrypt();

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}

// Function to initialize the key
void init_key() {
    int i;

    // Generate a random key
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

// Function to encrypt the message
void encrypt() {
    int i, j;
    char temp;

    // Loop through the message
    for (i = 0; i < strlen(message); i++) {
        // XOR the message with the key
        temp = message[i] ^ key[i % KEY_SIZE];

        // Encrypt the character
        if (temp > 127) {
            temp += 256;
        }

        // Store the encrypted character in the encrypted message
        encrypted_message[i] = temp;
    }
}

// Function to decrypt the message
void decrypt() {
    int i, j;
    char temp;

    // Loop through the encrypted message
    for (i = 0; i < strlen(encrypted_message); i++) {
        // XOR the encrypted character with the key
        temp = encrypted_message[i] ^ key[i % KEY_SIZE];

        // Decrypt the character
        if (temp > 127) {
            temp -= 256;
        }

        // Store the decrypted character in the message
        message[i] = temp;
    }
}