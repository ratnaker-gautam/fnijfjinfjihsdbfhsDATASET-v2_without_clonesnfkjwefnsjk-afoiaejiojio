//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to generate a random key of the specified size
void generate_key(char *key, int size) {
    const char *chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    for (int i = 0; i < size; i++) {
        key[i] = chars[rand() % strlen(chars)];
    }
    key[size] = '\0'; // Null terminate the string
}

// Function to encrypt the plaintext using the Vigenère cipher
void vigenere_encrypt(const char *plaintext, const char *key, char *ciphertext) {
    int key_length = strlen(key);
    int text_length = strlen(plaintext);
    
    for (int i = 0, j = 0; i < text_length; i++) {
        char p = plaintext[i];
        if (p >= 'A' && p <= 'Z') {
            ciphertext[i] = (p + (key[j % key_length] - 'A')) % 26 + 'A';
            j++;
        } else if (p >= 'a' && p <= 'z') {
            ciphertext[i] = (p + (key[j % key_length] - 'a')) % 26 + 'a';
            j++;
        } else {
            ciphertext[i] = p; // Non-alphabetic characters are not encrypted
        }
    }
    ciphertext[text_length] = '\0'; // Null terminate the string
}

// Function to decrypt the ciphertext using the Vigenère cipher
void vigenere_decrypt(const char *ciphertext, const char *key, char *plaintext) {
    int key_length = strlen(key);
    int text_length = strlen(ciphertext);
    
    for (int i = 0, j = 0; i < text_length; i++) {
        char c = ciphertext[i];
        if (c >= 'A' && c <= 'Z') {
            plaintext[i] = (c - (key[j % key_length] - 'A') + 26) % 26 + 'A';
            j++;
        } else if (c >= 'a' && c <= 'z') {
            plaintext[i] = (c - (key[j % key_length] - 'a') + 26) % 26 + 'a';
            j++;
        } else {
            plaintext[i] = c; // Non-alphabetic characters are not decrypted
        }
    }
    plaintext[text_length] = '\0'; // Null terminate the string
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator

    // Input plaintext
    char plaintext[256];
    printf("Enter the plaintext (no more than 255 characters): ");
    fgets(plaintext, sizeof(plaintext), stdin);
    // Remove newline character from fgets
    plaintext[strcspn(plaintext, "\n")] = 0;

    // Generate a random key of the same length as the plaintext
    int key_size = strlen(plaintext);
    char key[256];
    generate_key(key, key_size);
    printf("Generated Key: %s\n", key);

    // Encrypt the plaintext
    char ciphertext[256];
    vigenere_encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);

    // Decrypt the ciphertext back to plaintext
    char decrypted[256];
    vigenere_decrypt(ciphertext, key, decrypted);
    printf("Decrypted Text: %s\n", decrypted);

    return 0;
}