//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256

// ASCII Art Header
void printHeader() {
    printf("*************************************\n");
    printf(" *   Welcome to the Art of Crypt   *\n");
    printf(" *       Simple Substitution        *\n");
    printf(" *        Cipher Program            *\n");
    printf("*************************************\n");
}

// Function to create substitution alphabet
void createSubstitutionAlphabet(char *substitution) {
    const char *original = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *cipher = "QWERTYUIOPASDFGHJKLZXCVBNM";

    for (int i = 0; i < 26; i++) {
        substitution[original[i] - 'A'] = cipher[i];
    }
}

// Function to encrypt the plaintext
void encrypt(char *plaintext, char *substitution, char *ciphertext) {
    for (int i = 0; plaintext[i] != '\0'; i++) {
        if (plaintext[i] >= 'A' && plaintext[i] <= 'Z') {
            ciphertext[i] = substitution[plaintext[i] - 'A'];
        } else {
            ciphertext[i] = plaintext[i]; // Keep non-alphabet characters unchanged
        }
    }
    ciphertext[strlen(plaintext)] = '\0'; // Null-terminate the ciphertext
}

// Function to decrypt the ciphertext
void decrypt(char *ciphertext, char *substitution, char *plaintext) {
    for (int i = 0; ciphertext[i] != '\0'; i++) {
        if (ciphertext[i] >= 'A' && ciphertext[i] <= 'Z') {
            int pos = strchr(substitution, ciphertext[i]) - substitution;
            plaintext[i] = 'A' + pos; // Decrypt character
        } else {
            plaintext[i] = ciphertext[i]; // Keep non-alphabet characters unchanged
        }
    }
    plaintext[strlen(ciphertext)] = '\0'; // Null-terminate the plaintext
}

int main() {
    char plaintext[MAX_LEN], ciphertext[MAX_LEN];
    char substitution[26];

    printHeader();
    createSubstitutionAlphabet(substitution);

    printf("Enter a message to encrypt (in uppercase): ");
    fgets(plaintext, MAX_LEN, stdin);
    plaintext[strcspn(plaintext, "\n")] = '\0'; // Remove trailing newline

    // Encrypting the plaintext
    encrypt(plaintext, substitution, ciphertext);
    printf("Encrypted message: %s\n", ciphertext);

    // Decrypting the ciphertext
    char decryptedText[MAX_LEN];
    decrypt(ciphertext, substitution, decryptedText);
    printf("Decrypted message: %s\n", decryptedText);

    return 0;
}