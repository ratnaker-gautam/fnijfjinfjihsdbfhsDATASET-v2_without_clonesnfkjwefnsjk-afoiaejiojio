//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to encrypt a message using a simple substitution cipher
char *encrypt(const char *message, const char *key) {
    int message_length = strlen(message);
    int key_length = strlen(key);

    // Check if the key is valid
    if (key_length != 26) {
        fprintf(stderr, "Error: The key must be a 26-character string.\n");
        return NULL;
    }

    // Allocate memory for the encrypted message
    char *encrypted_message = malloc(message_length + 1);
    if (encrypted_message == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for the encrypted message.\n");
        return NULL;
    }

    // Encrypt the message
    for (int i = 0; i < message_length; i++) {
        char c = message[i];
        if (c >= 'a' && c <= 'z') {
            int index = c - 'a';
            encrypted_message[i] = key[index];
        } else if (c >= 'A' && c <= 'Z') {
            int index = c - 'A';
            encrypted_message[i] = toupper(key[index]);
        } else {
            encrypted_message[i] = c;
        }
    }

    // Null-terminate the encrypted message
    encrypted_message[message_length] = '\0';

    return encrypted_message;
}

// Function to decrypt a message using a simple substitution cipher
char *decrypt(const char *encrypted_message, const char *key) {
    int encrypted_message_length = strlen(encrypted_message);
    int key_length = strlen(key);

    // Check if the key is valid
    if (key_length != 26) {
        fprintf(stderr, "Error: The key must be a 26-character string.\n");
        return NULL;
    }

    // Allocate memory for the decrypted message
    char *decrypted_message = malloc(encrypted_message_length + 1);
    if (decrypted_message == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for the decrypted message.\n");
        return NULL;
    }

    // Decrypt the message
    for (int i = 0; i < encrypted_message_length; i++) {
        char c = encrypted_message[i];
        if (c >= 'a' && c <= 'z') {
            int index = key[c - 'a'] - 'a';
            decrypted_message[i] = index + 'a';
        } else if (c >= 'A' && c <= 'Z') {
            int index = key[c - 'A'] - 'A';
            decrypted_message[i] = index + 'A';
        } else {
            decrypted_message[i] = c;
        }
    }

    // Null-terminate the decrypted message
    decrypted_message[encrypted_message_length] = '\0';

    return decrypted_message;
}

int main(void) {
    // Get the message to encrypt
    char message[1024];
    printf("Enter the message to encrypt: ");
    fgets(message, sizeof(message), stdin);

    // Get the encryption key
    char key[27];
    printf("Enter the encryption key (a 26-character string): ");
    fgets(key, sizeof(key), stdin);

    // Encrypt the message
    char *encrypted_message = encrypt(message, key);
    if (encrypted_message == NULL) {
        return EXIT_FAILURE;
    }

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt the message
    char *decrypted_message = decrypt(encrypted_message, key);
    if (decrypted_message == NULL) {
        return EXIT_FAILURE;
    }

    // Print the decrypted message
    printf("Decrypted message: %s\n", decrypted_message);

    // Free the allocated memory
    free(encrypted_message);
    free(decrypted_message);

    return EXIT_SUCCESS;
}