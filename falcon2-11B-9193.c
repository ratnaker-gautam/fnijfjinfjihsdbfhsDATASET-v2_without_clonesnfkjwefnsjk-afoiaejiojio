//Falcon2-11B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_KEY_SIZE 1024
#define MAX_CIPHERTEXT_SIZE 1024
#define MAX_MSG_SIZE 1024

// Function to generate a random key
void generate_key(char *key, int size) {
    int i;
    for (i = 0; i < size; i++) {
        key[i] = 'a' + rand() % 26;
    }
    key[size] = '\0';
}

// Function to encrypt a message
void encrypt(char *plaintext, char *ciphertext, char *key) {
    int i, j, k;
    for (i = 0; i < strlen(plaintext); i++) {
        for (j = 0; j < strlen(key); j++) {
            k = (int) plaintext[i] ^ (int) key[j];
            ciphertext[i + j * MAX_MSG_SIZE] = 'a' + k % 26;
        }
    }
    ciphertext[strlen(plaintext)] = '\0';
}

// Function to decrypt a ciphertext
void decrypt(char *ciphertext, char *plaintext, char *key) {
    int i, j, k;
    for (i = 0; i < strlen(ciphertext); i++) {
        for (j = 0; j < strlen(key); j++) {
            k = (int) ciphertext[i] ^ (int) key[j];
            plaintext[i + j * MAX_MSG_SIZE] = 'a' + k % 26;
        }
    }
    plaintext[strlen(ciphertext)] = '\0';
}

int main() {
    char plaintext[MAX_MSG_SIZE];
    char ciphertext[MAX_CIPHERTEXT_SIZE];
    char key[MAX_KEY_SIZE];

    // Generate a random key
    generate_key(key, MAX_KEY_SIZE);

    // Encrypt the plaintext
    printf("Enter the plaintext: ");
    fgets(plaintext, MAX_MSG_SIZE, stdin);
    encrypt(plaintext, ciphertext, key);

    // Decrypt the ciphertext
    printf("Enter the ciphertext: ");
    fgets(ciphertext, MAX_CIPHERTEXT_SIZE, stdin);
    decrypt(ciphertext, plaintext, key);

    // Print the decrypted plaintext
    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}