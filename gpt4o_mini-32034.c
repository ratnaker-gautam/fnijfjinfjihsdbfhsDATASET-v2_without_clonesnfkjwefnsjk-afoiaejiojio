//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABETS 26

const char *key = "QWERTYUIOPASDFGHJKLZXCVBNM";
const char *alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

// Function Prototype Declarations
void encrypt(const char *input, char *output);
void decrypt(const char *input, char *output);
char encryptChar(char ch);
char decryptChar(char ch);

int main() {
    char plainText[256];
    char cipherText[256];
    char decryptedText[256];

    printf("Enter the text to encrypt (only uppercase A-Z): ");
    fgets(plainText, sizeof(plainText), stdin);
    plainText[strcspn(plainText, "\n")] = 0; // Remove newline

    encrypt(plainText, cipherText);
    printf("Encrypted Text: %s\n", cipherText);

    decrypt(cipherText, decryptedText);
    printf("Decrypted Text: %s\n", decryptedText);

    return 0;
}

// Function to encrypt the input text
void encrypt(const char *input, char *output) {
    size_t i = 0;
    while (input[i] != '\0') {
        output[i] = encryptChar(input[i]);
        i++;
    }
    output[i] = '\0'; // Null-terminate the encrypted string
}

// Function to decrypt the input text
void decrypt(const char *input, char *output) {
    size_t i = 0;
    while (input[i] != '\0') {
        output[i] = decryptChar(input[i]);
        i++;
    }
    output[i] = '\0'; // Null-terminate the decrypted string
}

// Function to encrypt a single character
char encryptChar(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return key[ch - 'A']; // Substitute according to the key
    }
    return ch; // Non-alphabetic characters remain unchanged
}

// Function to decrypt a single character
char decryptChar(char ch) {
    const char *position = strchr(key, ch);
    if (position != NULL) {
        return 'A' + (position - key); // Reverse the substitution
    }
    return ch; // Non-alphabetic characters remain unchanged
}