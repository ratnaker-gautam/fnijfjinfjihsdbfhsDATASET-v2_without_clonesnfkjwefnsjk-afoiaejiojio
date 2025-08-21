//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the magic number for Caesar cipher shift
#define SHIFT 3

// Function prototypes
void encrypt(char *input, char *output);
void decrypt(char *input, char *output);
void funny_message(const char *message);

// Main function - the labyrinth of cryptographic transformation
int main() {
    char message[256];
    char encrypted[256];
    char decrypted[256];

    funny_message("Behold the power of cryptography!");

    // Prompt the user for a message
    printf("Enter the message you wish to encrypt: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = '\0'; // Remove the newline

    // Encrypt the message
    encrypt(message, encrypted);
    printf("Encrypted message: %s\n", encrypted);

    // Decrypt the message
    decrypt(encrypted, decrypted);
    printf("Decrypted message: %s\n", decrypted);

    funny_message("You have conquered the cryptographic trial!");

    return 0;
}

// Encrypt function to twist the letters in a cryptographic dance
void encrypt(char *input, char *output) {
    int i;
    for (i = 0; input[i] != '\0'; i++) {
        // Shift characters while maintaining their nature
        if (input[i] >= 'a' && input[i] <= 'z') {
            output[i] = (input[i] - 'a' + SHIFT) % 26 + 'a';
        } else if (input[i] >= 'A' && input[i] <= 'Z') {
            output[i] = (input[i] - 'A' + SHIFT) % 26 + 'A';
        } else {
            output[i] = input[i]; // Non-alphabet characters remain the same
        }
    }
    output[i] = '\0'; // Null-terminate the string
}

// Decrypt function to unravel the twisted letters back to their origin
void decrypt(char *input, char *output) {
    int i;
    for (i = 0; input[i] != '\0'; i++) {
        // Shift back the characters as if unspooling the threads of time
        if (input[i] >= 'a' && input[i] <= 'z') {
            output[i] = (input[i] - 'a' - SHIFT + 26) % 26 + 'a'; // +26 to avoid negative
        } else if (input[i] >= 'A' && input[i] <= 'Z') {
            output[i] = (input[i] - 'A' - SHIFT + 26) % 26 + 'A'; // +26 to avoid negative
        } else {
            output[i] = input[i]; // Non-alphabet characters remain the same
        }
    }
    output[i] = '\0'; // Null-terminate the string
}

// A whimsical, quirky function that fabricates messages
void funny_message(const char *message) {
    printf("\n*** %s ***\n", message);
    printf("===================================\n");
}