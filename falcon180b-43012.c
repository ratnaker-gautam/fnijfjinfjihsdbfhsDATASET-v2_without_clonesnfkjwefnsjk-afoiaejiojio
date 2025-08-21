//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 256
#define MAX_MESSAGE_SIZE 1000

// Function to generate a key
void generate_key(char* key) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int key_size = rand() % MAX_KEY_SIZE + 1;
    for (int i = 0; i < key_size; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
    key[key_size] = '\0';
}

// Function to encrypt a message using the key
void encrypt(char* message, char* key) {
    int message_size = strlen(message);
    int key_size = strlen(key);
    char encrypted_message[MAX_MESSAGE_SIZE];
    int encrypted_message_size = 0;

    // Loop through each character in the message
    for (int i = 0; i < message_size; i++) {
        char c = message[i];

        // Encrypt the character using the key
        if (isalpha(c)) {
            c = 'a' + (c - 'a' + key[i % key_size] - 'a') % 26;
        } else if (isdigit(c)) {
            c = '0' + (c - '0' + key[i % key_size] - '0') % 10;
        }

        // Add the encrypted character to the encrypted message
        encrypted_message[encrypted_message_size++] = c;
    }
    encrypted_message[encrypted_message_size] = '\0';

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);
}

// Function to decrypt an encrypted message using the key
void decrypt(char* message, char* key) {
    int message_size = strlen(message);
    int key_size = strlen(key);
    char decrypted_message[MAX_MESSAGE_SIZE];
    int decrypted_message_size = 0;

    // Loop through each character in the message
    for (int i = 0; i < message_size; i++) {
        char c = message[i];

        // Decrypt the character using the key
        if (isalpha(c)) {
            c = 'a' + (c - 'a' - key[i % key_size] + 26) % 26;
        } else if (isdigit(c)) {
            c = '0' + (c - '0' - key[i % key_size] + 10) % 10;
        }

        // Add the decrypted character to the decrypted message
        decrypted_message[decrypted_message_size++] = c;
    }
    decrypted_message[decrypted_message_size] = '\0';

    // Print the decrypted message
    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char message[MAX_MESSAGE_SIZE];
    char key[MAX_KEY_SIZE];

    // Generate a key
    generate_key(key);

    // Prompt the user to enter a message
    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);

    // Remove the newline character from the message
    message[strcspn(message, "\n")] = '\0';

    // Encrypt the message using the key
    encrypt(message, key);

    // Decrypt the encrypted message using the key
    decrypt(message, key);

    return 0;
}