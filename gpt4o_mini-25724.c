//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SHIFT 3
#define MAX_SIZE 256

void encrypt_recursive(char *input, char *output, int index) {
    if (index < strlen(input)) {
        // Encrypt the current character
        output[index] = input[index] + SHIFT;

        // Call recursively for the next character
        encrypt_recursive(input, output, index + 1);
    } else {
        output[index] = '\0'; // Null-terminate the output string
    }
}

void decrypt_recursive(char *input, char *output, int index) {
    if (index < strlen(input)) {
        // Decrypt the current character
        output[index] = input[index] - SHIFT;

        // Call recursively for the next character
        decrypt_recursive(input, output, index + 1);
    } else {
        output[index] = '\0'; // Null-terminate the output string
    }
}

int main() {
    char input[MAX_SIZE];
    char encrypted[MAX_SIZE];
    char decrypted[MAX_SIZE];

    printf("Enter a string to encrypt: ");
    fgets(input, MAX_SIZE, stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    // Encrypt the input
    encrypt_recursive(input, encrypted, 0);
    printf("Encrypted string: %s\n", encrypted);

    // Decrypt the encrypted string
    decrypt_recursive(encrypted, decrypted, 0);
    printf("Decrypted string: %s\n", decrypted);

    return 0;
}