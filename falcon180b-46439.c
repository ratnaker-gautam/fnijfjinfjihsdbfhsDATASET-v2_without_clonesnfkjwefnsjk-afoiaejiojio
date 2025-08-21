//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 32
#define MAX_PLAINTEXT_SIZE 1000
#define MAX_CIPHERTEXT_SIZE (MAX_PLAINTEXT_SIZE + 1)

// Encrypts the plaintext using the key
void encrypt(char* plaintext, char* key, char* ciphertext) {
    int i, j;
    for (i = 0, j = 0; i < strlen(plaintext); i++) {
        if (isalpha(plaintext[i])) {
            ciphertext[j++] = (((int)plaintext[i] + (int)key[i % strlen(key)]) % 26) + 'A';
        } else {
            ciphertext[j++] = plaintext[i];
        }
    }
    ciphertext[j] = '\0';
}

// Decrypts the ciphertext using the key
void decrypt(char* ciphertext, char* key, char* plaintext) {
    int i, j;
    for (i = 0, j = 0; i < strlen(ciphertext); i++) {
        if (isalpha(ciphertext[i])) {
            plaintext[j++] = (((int)ciphertext[i] - (int)key[i % strlen(key)]) % 26) + 'A';
        } else {
            plaintext[j++] = ciphertext[i];
        }
    }
    plaintext[j] = '\0';
}

// Generates a random key of length key_size
void generate_key(char* key, int key_size) {
    int i;
    for (i = 0; i < key_size; i++) {
        key[i] = 'A' + rand() % 26;
    }
    key[key_size] = '\0';
}

int main() {
    char plaintext[MAX_PLAINTEXT_SIZE];
    char ciphertext[MAX_CIPHERTEXT_SIZE];
    char key[MAX_KEY_SIZE];

    // Get plaintext from user
    printf("Enter plaintext: ");
    fgets(plaintext, MAX_PLAINTEXT_SIZE, stdin);

    // Remove newline character from plaintext
    plaintext[strcspn(plaintext, "\n")] = '\0';

    // Generate random key
    generate_key(key, strlen(plaintext));

    // Encrypt plaintext using key
    encrypt(plaintext, key, ciphertext);

    // Print ciphertext
    printf("Ciphertext: %s\n", ciphertext);

    // Decrypt ciphertext using key
    decrypt(ciphertext, key, plaintext);

    // Print decrypted plaintext
    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}