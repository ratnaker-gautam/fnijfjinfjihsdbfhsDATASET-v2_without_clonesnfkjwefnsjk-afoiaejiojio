//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to generate a random key for encryption and decryption
void generateKey(char *key, int length) {
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < length; i++) {
        key[i] = charset[rand() % (sizeof(charset) - 1)];
    }
    key[length] = '\0';
}

// Function to encrypt the plaintext using the Vigenère cipher
void encrypt(char *plaintext, char *key, char *ciphertext) {
    int i, j = 0;
    int key_length = strlen(key);
    for (i = 0; i < strlen(plaintext); i++) {
        if (plaintext[i] >= 'a' && plaintext[i] <= 'z') {
            ciphertext[i] = (plaintext[i] + key[j % key_length] - 2 * 'a') % 26 + 'a';
            j++;
        } else if (plaintext[i] >= 'A' && plaintext[i] <= 'Z') {
            ciphertext[i] = (plaintext[i] + key[j % key_length] - 2 * 'A') % 26 + 'A';
            j++;
        } else {
            ciphertext[i] = plaintext[i]; // Non-alphabetical characters are not changed
        }
    }
    ciphertext[i] = '\0';
}

// Function to decrypt the ciphertext using the Vigenère cipher
void decrypt(char *ciphertext, char *key, char *plaintext) {
    int i, j = 0;
    int key_length = strlen(key);
    for (i = 0; i < strlen(ciphertext); i++) {
        if (ciphertext[i] >= 'a' && ciphertext[i] <= 'z') {
            plaintext[i] = (ciphertext[i] - key[j % key_length] + 26) % 26 + 'a';
            j++;
        } else if (ciphertext[i] >= 'A' && ciphertext[i] <= 'Z') {
            plaintext[i] = (ciphertext[i] - key[j % key_length] + 26) % 26 + 'A';
            j++;
        } else {
            plaintext[i] = ciphertext[i]; // Non-alphabetical characters are not changed
        }
    }
    plaintext[i] = '\0';
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    char key[16];
    generateKey(key, sizeof(key) - 1);
    
    char plaintext[256];
    printf("Enter plaintext (max 255 characters): ");
    fgets(plaintext, sizeof(plaintext), stdin);
    
    // Removing newline character if present
    plaintext[strcspn(plaintext, "\n")] = '\0';

    char ciphertext[256];
    encrypt(plaintext, key, ciphertext);
    
    printf("Generated Key: %s\n", key);
    printf("Ciphertext: %s\n", ciphertext);

    char decryptedtext[256];
    decrypt(ciphertext, key, decryptedtext);
    printf("Decrypted Text: %s\n", decryptedtext);

    return 0;
}