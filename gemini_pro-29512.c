//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the encryption key and the maximum size of the text to be encrypted
#define KEY "MySecretEncryptionKey"
#define MAX_TEXT_SIZE 1024

// Function to encrypt the text using the XOR encryption algorithm
void encrypt_text(char* text, int text_size) {
    int key_length = strlen(KEY);

    for (int i = 0; i < text_size; i++) {
        // XOR each character of the text with the corresponding character of the key
        text[i] ^= KEY[i % key_length];
    }
}

// Function to decrypt the text using the XOR encryption algorithm
void decrypt_text(char* text, int text_size) {
    int key_length = strlen(KEY);

    for (int i = 0; i < text_size; i++) {
        // XOR each character of the text with the corresponding character of the key
        text[i] ^= KEY[i % key_length];
    }
}

int main() {
    // Get the text to be encrypted from the user
    char text[MAX_TEXT_SIZE];
    printf("Enter the text to be encrypted: ");
    fgets(text, MAX_TEXT_SIZE, stdin);

    // Remove the newline character from the text
    text[strcspn(text, "\n")] = 0;

    // Get the size of the text
    int text_size = strlen(text);

    // Encrypt the text
    encrypt_text(text, text_size);

    // Print the encrypted text
    printf("Encrypted text: %s\n", text);

    // Decrypt the text
    decrypt_text(text, text_size);

    // Print the decrypted text
    printf("Decrypted text: %s\n", text);

    return 0;
}