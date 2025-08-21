//Code Llama-13B DATASET v1.0 Category: Modern Encryption ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A simple encryption function that uses a Caesar Cipher
// The Caesar Cipher is a simple encryption method where each letter is shifted by a fixed number of positions
// In this example, the shift is 3

// Function to encrypt a string using Caesar Cipher
void encrypt(char* plaintext, char* key) {
    int i, j;
    for (i = 0, j = 0; plaintext[i] != '\0'; i++, j++) {
        if (plaintext[i] >= 'a' && plaintext[i] <= 'z') {
            plaintext[i] = (plaintext[i] - 'a' + 3) % 26 + 'a';
        } else if (plaintext[i] >= 'A' && plaintext[i] <= 'Z') {
            plaintext[i] = (plaintext[i] - 'A' + 3) % 26 + 'A';
        }
    }
}

// Function to decrypt a string using Caesar Cipher
void decrypt(char* ciphertext, char* key) {
    int i, j;
    for (i = 0, j = 0; ciphertext[i] != '\0'; i++, j++) {
        if (ciphertext[i] >= 'a' && ciphertext[i] <= 'z') {
            ciphertext[i] = (ciphertext[i] - 'a' - 3) % 26 + 'a';
        } else if (ciphertext[i] >= 'A' && ciphertext[i] <= 'Z') {
            ciphertext[i] = (ciphertext[i] - 'A' - 3) % 26 + 'A';
        }
    }
}

// Example usage of the encryption functions
int main() {
    char plaintext[100];
    char ciphertext[100];
    char key[100];

    printf("Enter the plaintext: ");
    fgets(plaintext, 100, stdin);

    printf("Enter the key: ");
    fgets(key, 100, stdin);

    encrypt(plaintext, key);
    printf("Encrypted text: %s\n", plaintext);

    decrypt(ciphertext, key);
    printf("Decrypted text: %s\n", ciphertext);

    return 0;
}