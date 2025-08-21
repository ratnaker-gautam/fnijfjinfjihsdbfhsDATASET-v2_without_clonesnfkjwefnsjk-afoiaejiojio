//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 64
#define MAX_MESSAGE_LENGTH 1024

// Function to generate a random key
void generate_key(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

// Function to encrypt the message using the key
void encrypt_message(char* message, char* key, int key_length) {
    for (int i = 0; i < strlen(message); i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            message[i] = (message[i] - 'a' + key_length) % 26 + 'a';
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            message[i] = (message[i] - 'A' + key_length) % 26 + 'a';
        }
    }
}

// Function to decrypt the message using the key
void decrypt_message(char* message, char* key, int key_length) {
    for (int i = 0; i < strlen(message); i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            message[i] = (message[i] - 'a' - key_length + 26) % 26 + 'a';
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            message[i] = (message[i] - 'A' - key_length + 26) % 26 + 'a';
        }
    }
}

int main() {
    srand(time(NULL));

    // Generate a random key
    char key[MAX_KEY_LENGTH];
    generate_key(key, rand() % MAX_KEY_LENGTH + 1);

    // Get the message from the user
    char message[MAX_MESSAGE_LENGTH];
    printf("Enter a message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Encrypt the message using the key
    char encrypted_message[MAX_MESSAGE_LENGTH];
    encrypt_message(message, key, strlen(key));
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt the message using the key
    char decrypted_message[MAX_MESSAGE_LENGTH];
    decrypt_message(encrypted_message, key, strlen(key));
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}