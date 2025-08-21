//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET_SIZE 26

// Function to create a substitution cipher key
void createCipherKey(char key[ALPHABET_SIZE]) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        key[i] = 'A' + (i + 3) % ALPHABET_SIZE; // Simple right shift by 3
    }
}

// Function to encrypt the plaintext using the cipher key
void encrypt(const char *plaintext, char *ciphertext, const char key[ALPHABET_SIZE]) {
    for (int i = 0; plaintext[i] != '\0'; i++) {
        if (plaintext[i] >= 'A' && plaintext[i] <= 'Z') {
            ciphertext[i] = key[plaintext[i] - 'A'];
        } else if (plaintext[i] >= 'a' && plaintext[i] <= 'z') {
            ciphertext[i] = key[plaintext[i] - 'a'] + 32; // Convert to lowercase
        } else {
            ciphertext[i] = plaintext[i]; // Non-alphabet characters remain unchanged
        }
    }
}

// Function to decrypt the ciphertext using the cipher key
void decrypt(const char *ciphertext, char *plaintext, const char key[ALPHABET_SIZE]) {
    char reverseKey[ALPHABET_SIZE];
    // Create reverse key for decryption
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        reverseKey[key[i] - 'A'] = 'A' + i;
    }

    for (int i = 0; ciphertext[i] != '\0'; i++) {
        if (ciphertext[i] >= 'A' && ciphertext[i] <= 'Z') {
            plaintext[i] = reverseKey[ciphertext[i] - 'A'];
        } else if (ciphertext[i] >= 'a' && ciphertext[i] <= 'z') {
            plaintext[i] = reverseKey[ciphertext[i] - 'a'] + 32; // Convert to lowercase
        } else {
            plaintext[i] = ciphertext[i]; // Non-alphabet characters remain unchanged
        }
    }
}

// Main program
int main() {
    char key[ALPHABET_SIZE];
    char plaintext[256];
    char ciphertext[256];
    char decryptedtext[256];

    createCipherKey(key); // Generate the substitution cipher key

    printf("Enter the plaintext (up to 255 characters): ");
    fgets(plaintext, sizeof(plaintext), stdin);
    plaintext[strcspn(plaintext, "\n")] = 0; // Remove newline character from input

    encrypt(plaintext, ciphertext, key); // Encrypt the plaintext
    ciphertext[strlen(plaintext)] = '\0'; // Null-terminate ciphertext

    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, decryptedtext, key); // Decrypt the ciphertext
    decryptedtext[strlen(plaintext)] = '\0'; // Null-terminate decrypted text

    printf("Decrypted Text: %s\n", decryptedtext);

    return 0;
}