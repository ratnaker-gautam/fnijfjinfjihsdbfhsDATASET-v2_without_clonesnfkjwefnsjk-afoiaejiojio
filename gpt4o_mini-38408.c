//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_DATA_LEN 1024
#define KEY_LEN 16

// Function prototypes
void generate_key(char *key);
void encrypt(char *text, char *key, char *output);
void decrypt(char *cipher, char *key, char *output);
void display_banner();

int main() {
    char key[KEY_LEN + 1];
    char plaintext[MAX_DATA_LEN], ciphertext[MAX_DATA_LEN], decryptedtext[MAX_DATA_LEN];

    display_banner();

    // Generate a cryptographic key
    generate_key(key);
    printf("Your secret key: %s\n", key);

    // Input plaintext
    printf("Enter plaintext (max %d characters): ", MAX_DATA_LEN - 1);
    fgets(plaintext, MAX_DATA_LEN, stdin);
    plaintext[strcspn(plaintext, "\n")] = 0; // Remove trailing newline

    // Encrypt the plaintext
    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);

    // Decrypt the ciphertext
    decrypt(ciphertext, key, decryptedtext);
    printf("Decrypted text: %s\n", decryptedtext);

    return 0;
}

void display_banner() {
    printf("=======================================\n");
    printf("           CYBERPUNK CRYPTOR          \n");
    printf("              - by CYBER GURU -        \n");
    printf("  Unravel the secrets of the Dark Net  \n");
    printf("=======================================\n");
}

void generate_key(char *key) {
    const char *charset = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()-_=+[]{}|;:,.<>?";
    int i;

    // Seed the random number generator
    srand(time(NULL));

    for (i = 0; i < KEY_LEN; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
    key[KEY_LEN] = '\0'; // Null-terminate the string
}

void encrypt(char *text, char *key, char *output) {
    size_t len = strlen(text);
    for (size_t i = 0; i < len; i++) {
        output[i] = text[i] ^ key[i % KEY_LEN]; // XOR encryption
    }
    output[len] = '\0'; // Null-terminate the string
}

void decrypt(char *cipher, char *key, char *output) {
    size_t len = strlen(cipher);
    for (size_t i = 0; i < len; i++) {
        output[i] = cipher[i] ^ key[i % KEY_LEN]; // XOR decryption
    }
    output[len] = '\0'; // Null-terminate the string
}