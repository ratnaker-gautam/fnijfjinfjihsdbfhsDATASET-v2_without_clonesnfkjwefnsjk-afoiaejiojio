//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_LENGTH 16
#define MAX_INPUT_LENGTH 1024

// Function to generate a random key
void generate_key(char* key) {
    const char* charset = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()";
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
}

// Function to encrypt the input using the key
void encrypt(char* input, char* key, char* output) {
    for (int i = 0; i < strlen(input); i++) {
        output[i] = input[i] ^ key[i % MAX_KEY_LENGTH];
    }
}

// Function to decrypt the input using the key
void decrypt(char* input, char* key, char* output) {
    for (int i = 0; i < strlen(input); i++) {
        output[i] = input[i] ^ key[i % MAX_KEY_LENGTH];
    }
}

int main() {
    char key[MAX_KEY_LENGTH];
    char input[MAX_INPUT_LENGTH];
    char output[MAX_INPUT_LENGTH];

    // Get input from user
    printf("Enter the input to encrypt: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Generate a random key
    generate_key(key);

    // Encrypt the input using the key
    encrypt(input, key, output);

    // Print the encrypted output
    printf("Encrypted output: %s\n", output);

    // Decrypt the output using the key
    decrypt(output, key, input);

    // Print the decrypted input
    printf("Decrypted input: %s\n", input);

    return 0;
}