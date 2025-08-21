//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

// Function to generate a random key
void generate_key(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

// Function to encrypt the message using the key
void encrypt(char* message, char* key, char* encrypted_message) {
    int message_length = strlen(message);
    int key_length = strlen(key);

    // Handle edge cases
    if (message_length == 0 || key_length == 0) {
        strcpy(encrypted_message, "");
        return;
    }

    // Initialize variables
    int j = 0;
    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            encrypted_message[i] = key[(j % key_length)];
            j++;
        } else {
            encrypted_message[i] = message[i];
        }
    }
    encrypted_message[message_length] = '\0';
}

// Function to decrypt the message using the key
void decrypt(char* encrypted_message, char* key, char* decrypted_message) {
    int encrypted_message_length = strlen(encrypted_message);
    int key_length = strlen(key);

    // Handle edge cases
    if (encrypted_message_length == 0 || key_length == 0) {
        strcpy(decrypted_message, "");
        return;
    }

    // Initialize variables
    int j = 0;
    for (int i = 0; i < encrypted_message_length; i++) {
        if (isalpha(encrypted_message[i])) {
            int k = 0;
            while (isalpha(key[k]) && key[k]!= encrypted_message[i]) {
                k = (k + 1) % key_length;
            }
            decrypted_message[i] = key[(j % key_length)];
            j++;
        } else {
            decrypted_message[i] = encrypted_message[i];
        }
    }
    decrypted_message[encrypted_message_length] = '\0';
}

// Function to generate a random message
void generate_message(char* message, int length) {
    for (int i = 0; i < length; i++) {
        message[i] = rand() % 26 + 'a';
    }
    message[length] = '\0';
}

int main() {
    srand(time(NULL));

    // Generate a random key
    char key[MAX_KEY_LENGTH];
    generate_key(key, rand() % MAX_KEY_LENGTH + 1);

    // Generate a random message
    char message[MAX_MESSAGE_LENGTH];
    generate_message(message, rand() % MAX_MESSAGE_LENGTH + 1);

    // Encrypt the message using the key
    char encrypted_message[MAX_MESSAGE_LENGTH];
    encrypt(message, key, encrypted_message);

    // Decrypt the encrypted message using the key
    char decrypted_message[MAX_MESSAGE_LENGTH];
    decrypt(encrypted_message, key, decrypted_message);

    // Print the original message, encrypted message, and decrypted message
    printf("Original message: %s\n", message);
    printf("Encrypted message: %s\n", encrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}