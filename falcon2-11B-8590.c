//Falcon2-11B DATASET v1.0 Category: Encryption ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define KEY_SIZE 16

// Encryption function
void encrypt(char* plaintext, char* key) {
    int i;
    for (i = 0; i < strlen(plaintext); i++) {
        int ascii_value = plaintext[i] - 'A';
        ascii_value ^= key[i % KEY_SIZE];
        plaintext[i] = (char)ascii_value + 'A';
    }
}

// Decryption function
void decrypt(char* ciphertext, char* key) {
    int i;
    for (i = 0; i < strlen(ciphertext); i++) {
        int ascii_value = ciphertext[i] - 'A';
        ascii_value ^= key[i % KEY_SIZE];
        ciphertext[i] = (char)ascii_value + 'A';
    }
}

int main() {
    char plaintext[100], ciphertext[100];
    char key[KEY_SIZE];

    // Prompt user for input
    printf("Enter the plaintext: ");
    fgets(plaintext, sizeof(plaintext), stdin);
    plaintext[strcspn(plaintext, "\n")] = '\0';

    // Generate random key
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = (char)(rand() % 26 + 'A');
    }

    // Prompt user for key input
    printf("Enter the encryption key: ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    // Encrypt plaintext
    encrypt(plaintext, key);
    printf("Encrypted text: %s\n", ciphertext);

    // Decrypt ciphertext
    decrypt(ciphertext, key);
    printf("Decrypted text: %s\n", plaintext);

    return 0;
}