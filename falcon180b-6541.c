//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 32
#define MAX_BLOCK_SIZE 16

// Function prototypes
void generate_key(char* key, int key_size);
void encrypt(char* plaintext, char* key, char* ciphertext);
void decrypt(char* ciphertext, char* key, char* plaintext);

int main() {
    char key[MAX_KEY_SIZE + 1];
    char plaintext[MAX_BLOCK_SIZE + 1];
    char ciphertext[MAX_BLOCK_SIZE + 1];

    // Generate a random key
    generate_key(key, MAX_KEY_SIZE);

    // Encrypt the plaintext
    printf("Enter plaintext: ");
    scanf("%s", plaintext);
    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);

    // Decrypt the ciphertext
    decrypt(ciphertext, key, plaintext);
    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}

// Generate a random key of the given size
void generate_key(char* key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_size] = '\0';
}

// Encrypt the plaintext using the given key
void encrypt(char* plaintext, char* key, char* ciphertext) {
    int j = 0;
    for (int i = 0; i < strlen(plaintext); i++) {
        char c = plaintext[i];
        if (isalpha(c)) {
            c = (c - 'a' + 26 - key[j % strlen(key)]) % 26 + 'a';
            ciphertext[i] = c;
            j++;
        } else {
            ciphertext[i] = c;
        }
    }
}

// Decrypt the ciphertext using the given key
void decrypt(char* ciphertext, char* key, char* plaintext) {
    int j = 0;
    for (int i = 0; i < strlen(ciphertext); i++) {
        char c = ciphertext[i];
        if (isalpha(c)) {
            c = (c - 'a' + key[j % strlen(key)]) % 26 + 'a';
            plaintext[i] = c;
            j++;
        } else {
            plaintext[i] = c;
        }
    }
}