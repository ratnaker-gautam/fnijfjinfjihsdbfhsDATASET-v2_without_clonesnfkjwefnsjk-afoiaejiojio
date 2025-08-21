//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_KEY_LENGTH 20
#define MAX_MESSAGE_LENGTH 100

// Structure to hold the encryption parameters
typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
} encryption_params;

// Function to encrypt a message using the Caesar cipher
void encrypt_message(char *message, encryption_params *params) {
    int i, j, k;
    char c, d;

    // Check if the message is empty
    if (message[0] == '\0') {
        printf("Error: No message provided\n");
        return;
    }

    // Calculate the number of times the key should be applied
    int num_applications = strlen(message) / params->key_length;

    // Apply the key to the message
    for (i = 0; i < num_applications; i++) {
        for (j = 0; j < params->key_length; j++) {
            c = message[i * params->key_length + j];
            d = (c + params->key_length - 1) % 26 + 'A';
            message[i * params->key_length + j] = d;
        }
    }

    // Print the encrypted message
    printf("Encrypted message: %s\n", message);
}

// Function to decrypt a message using the Caesar cipher
void decrypt_message(char *message, encryption_params *params) {
    int i, j, k;
    char c, d;

    // Check if the message is empty
    if (message[0] == '\0') {
        printf("Error: No message provided\n");
        return;
    }

    // Calculate the number of times the key should be applied
    int num_applications = strlen(message) / params->key_length;

    // Apply the key to the message in reverse
    for (i = 0; i < num_applications; i++) {
        for (j = 0; j < params->key_length; j++) {
            c = message[i * params->key_length + j];
            d = (c - params->key_length + 1) % 26 + 'A';
            message[i * params->key_length + j] = d;
        }
    }

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);
}

int main() {
    char message[] = "Hello, world!";
    encryption_params params;

    // Get the key from the user
    printf("Enter the encryption key (up to 20 characters): ");
    fgets(params.key, sizeof(params.key), stdin);
    params.key_length = strlen(params.key);

    // Encrypt the message
    encrypt_message(message, &params);

    // Decrypt the message
    decrypt_message(message, &params);

    return 0;
}