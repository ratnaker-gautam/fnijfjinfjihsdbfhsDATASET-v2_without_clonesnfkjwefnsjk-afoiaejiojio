//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_PLAINTEXT_LENGTH 1000
#define MAX_CIPHERTEXT_LENGTH (MAX_PLAINTEXT_LENGTH + 1)

// Function to generate a random key
void generate_key(char key[MAX_KEY_LENGTH]) {
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_LENGTH - 1] = '\0';
}

// Function to encrypt the plaintext using the key
void encrypt(char plaintext[MAX_PLAINTEXT_LENGTH], char key[MAX_KEY_LENGTH], char ciphertext[MAX_CIPHERTEXT_LENGTH]) {
    int j = 0;
    for (int i = 0; i < strlen(plaintext); i++) {
        if (isalpha(plaintext[i])) {
            ciphertext[i] = 'a' + ((int) plaintext[i] + (int) key[j % strlen(key)]) % 26;
            j++;
        } else {
            ciphertext[i] = plaintext[i];
        }
    }
    ciphertext[strlen(plaintext)] = '\0';
}

// Function to decrypt the ciphertext using the key
void decrypt(char ciphertext[MAX_CIPHERTEXT_LENGTH], char key[MAX_KEY_LENGTH], char plaintext[MAX_PLAINTEXT_LENGTH]) {
    int j = 0;
    for (int i = 0; i < strlen(ciphertext); i++) {
        if (isalpha(ciphertext[i])) {
            plaintext[i] = 'a' + (26 - ((int) ciphertext[i] - (int) key[j % strlen(key)])) % 26;
            j++;
        } else {
            plaintext[i] = ciphertext[i];
        }
    }
    plaintext[strlen(ciphertext)] = '\0';
}

// Function to print the key
void print_key(char key[MAX_KEY_LENGTH]) {
    for (int i = 0; i < strlen(key); i++) {
        printf("%c", key[i]);
    }
    printf("\n");
}

int main() {
    char plaintext[MAX_PLAINTEXT_LENGTH];
    char key[MAX_KEY_LENGTH];
    char ciphertext[MAX_CIPHERTEXT_LENGTH];

    // Get the plaintext from the user
    printf("Enter the plaintext: ");
    fgets(plaintext, MAX_PLAINTEXT_LENGTH, stdin);

    // Generate a random key
    generate_key(key);

    // Encrypt the plaintext using the key
    encrypt(plaintext, key, ciphertext);

    // Print the key and ciphertext
    printf("Key: ");
    print_key(key);
    printf("Ciphertext: ");
    for (int i = 0; i < strlen(ciphertext); i++) {
        printf("%c", ciphertext[i]);
    }
    printf("\n");

    // Decrypt the ciphertext using the key
    decrypt(ciphertext, key, plaintext);

    // Print the decrypted plaintext
    printf("Decrypted plaintext: ");
    for (int i = 0; i < strlen(plaintext); i++) {
        printf("%c", plaintext[i]);
    }
    printf("\n");

    return 0;
}