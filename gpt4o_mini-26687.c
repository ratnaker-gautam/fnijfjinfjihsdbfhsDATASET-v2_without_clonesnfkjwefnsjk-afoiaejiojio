//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 256
#define KEY 5 // Simple Caesar Cipher Key

// Function to encrypt a plain text using Caesar Cipher technique
void encrypt(const char *plaintext, char *ciphertext, int key) {
    for (int i = 0; plaintext[i] != '\0'; i++) {
        char c = plaintext[i];

        // Check if the character is an uppercase letter
        if (isupper(c)) {
            ciphertext[i] = (c + key - 'A') % 26 + 'A';
        }
        // Check if the character is a lowercase letter
        else if (islower(c)) {
            ciphertext[i] = (c + key - 'a') % 26 + 'a';
        }
        // Non-alphabetical characters remain the same
        else {
            ciphertext[i] = c;
        }
    }
    ciphertext[strlen(plaintext)] = '\0'; // Null-terminate the ciphertext
}

// Function to decrypt a ciphertext using Caesar Cipher technique
void decrypt(const char *ciphertext, char *plaintext, int key) {
    for (int i = 0; ciphertext[i] != '\0'; i++) {
        char c = ciphertext[i];

        // Check if the character is an uppercase letter
        if (isupper(c)) {
            plaintext[i] = (c - key + 26 - 'A') % 26 + 'A';
        }
        // Check if the character is a lowercase letter
        else if (islower(c)) {
            plaintext[i] = (c - key + 26 - 'a') % 26 + 'a';
        }
        // Non-alphabetical characters remain the same
        else {
            plaintext[i] = c;
        }
    }
    plaintext[strlen(ciphertext)] = '\0'; // Null-terminate the plaintext
}

int main() {
    char plaintext[MAX_LEN];
    char ciphertext[MAX_LEN];
    char decryptedtext[MAX_LEN];

    printf("Enter text to encrypt (maximum %d characters): ", MAX_LEN - 1);
    fgets(plaintext, MAX_LEN, stdin);
    plaintext[strcspn(plaintext, "\n")] = 0; // Removing newline character

    printf("\nPlaintext: %s\n", plaintext);

    // Encrypting the plaintext
    encrypt(plaintext, ciphertext, KEY);
    printf("Encrypted text: %s\n", ciphertext);

    // Decrypting back to plaintext
    decrypt(ciphertext, decryptedtext, KEY);
    printf("Decrypted text: %s\n", decryptedtext);

    return 0;
}