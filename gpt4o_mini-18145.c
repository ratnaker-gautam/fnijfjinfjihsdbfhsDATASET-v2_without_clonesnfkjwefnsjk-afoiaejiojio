//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SHIFT 4  // The number of positions to shift in the Caesar Cipher
#define MAX 256  // Maximum length of the input message

void encrypt(char *message, char *encrypted) {
    for (int i = 0; i < strlen(message); i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            encrypted[i] = (message[i] - 'a' + SHIFT) % 26 + 'a';
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            encrypted[i] = (message[i] - 'A' + SHIFT) % 26 + 'A';
        } else {
            encrypted[i] = message[i];  // non-alphabetic characters remain unchanged
        }
    }
    encrypted[strlen(message)] = '\0';  // Null-terminate the encrypted string
}

void decrypt(char *encrypted, char *decrypted) {
    for (int i = 0; i < strlen(encrypted); i++) {
        if (encrypted[i] >= 'a' && encrypted[i] <= 'z') {
            decrypted[i] = (encrypted[i] - 'a' - SHIFT + 26) % 26 + 'a';
        } else if (encrypted[i] >= 'A' && encrypted[i] <= 'Z') {
            decrypted[i] = (encrypted[i] - 'A' - SHIFT + 26) % 26 + 'A';
        } else {
            decrypted[i] = encrypted[i];  // non-alphabetic characters remain unchanged
        }
    }
    decrypted[strlen(encrypted)] = '\0';  // Null-terminate the decrypted string
}

void generate_key(int length, char *key) {
    srand(time(NULL));  // Seed the random number generator
    for (int i = 0; i < length; i++) {
        key[i] = 'a' + rand() % 26;  // Generate a random lowercase letter
    }
    key[length] = '\0';  // Null-terminate the key string
}

void vigenere_encrypt(char *message, char *key, char *encrypted) {
    int key_length = strlen(key);
    for (int i = 0, j = 0; i < strlen(message); i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            encrypted[i] = (message[i] - 'a' + key[j % key_length] - 'a') % 26 + 'a';
            j++;
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            encrypted[i] = (message[i] - 'A' + key[j % key_length] - 'a') % 26 + 'A';
            j++;
        } else {
            encrypted[i] = message[i];  // non-alphabetic characters remain unchanged
        }
    }
    encrypted[strlen(message)] = '\0';  // Null-terminate the encrypted string
}

void vigenere_decrypt(char *encrypted, char *key, char *decrypted) {
    int key_length = strlen(key);
    for (int i = 0, j = 0; i < strlen(encrypted); i++) {
        if (encrypted[i] >= 'a' && encrypted[i] <= 'z') {
            decrypted[i] = (encrypted[i] - 'a' - (key[j % key_length] - 'a') + 26) % 26 + 'a';
            j++;
        } else if (encrypted[i] >= 'A' && encrypted[i] <= 'Z') {
            decrypted[i] = (encrypted[i] - 'A' - (key[j % key_length] - 'a') + 26) % 26 + 'A';
            j++;
        } else {
            decrypted[i] = encrypted[i];  // non-alphabetic characters remain unchanged
        }
    }
    decrypted[strlen(encrypted)] = '\0';  // Null-terminate the decrypted string
}

int main() {
    char message[MAX], encrypted[MAX], decrypted[MAX];
    char key[100];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX, stdin);
    message[strcspn(message, "\n")] = 0;  // Remove the newline character

    // Encrypt using Caesar Cipher
    encrypt(message, encrypted);
    printf("Encrypted message (Caesar Cipher): %s\n", encrypted);

    // Decrypt using Caesar Cipher
    decrypt(encrypted, decrypted);
    printf("Decrypted message (Caesar Cipher): %s\n", decrypted);

    // Generate a random key for Vigenere Cipher
    int key_length = 8;  // Length of the Vigenere cipher key
    generate_key(key_length, key);
    printf("Generated Vigenere Cipher Key: %s\n", key);

    // Encrypt using Vigenere Cipher
    vigenere_encrypt(message, key, encrypted);
    printf("Encrypted message (Vigenere Cipher): %s\n", encrypted);

    // Decrypt using Vigenere Cipher
    vigenere_decrypt(encrypted, key, decrypted);
    printf("Decrypted message (Vigenere Cipher): %s\n", decrypted);

    return 0;
}