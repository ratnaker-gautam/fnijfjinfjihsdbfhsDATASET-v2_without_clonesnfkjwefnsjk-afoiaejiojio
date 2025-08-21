//Code Llama-13B DATASET v1.0 Category: File Encyptor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the encryption key
#define KEY 12345678

// Define the encryption algorithm
void encrypt(char *input, char *output) {
    int i, j;
    for (i = 0, j = 0; input[i] != '\0'; i++, j++) {
        output[j] = input[i] + KEY;
    }
    output[j] = '\0';
}

// Define the decryption algorithm
void decrypt(char *input, char *output) {
    int i, j;
    for (i = 0, j = 0; input[i] != '\0'; i++, j++) {
        output[j] = input[i] - KEY;
    }
    output[j] = '\0';
}

// Define the main function
int main() {
    // Declare variables
    char input[100], output[100];

    // Take input from user
    printf("Enter the text to encrypt: ");
    fgets(input, 100, stdin);

    // Encrypt the input
    encrypt(input, output);

    // Print the encrypted text
    printf("Encrypted text: %s\n", output);

    // Take input from user
    printf("Enter the encrypted text to decrypt: ");
    fgets(input, 100, stdin);

    // Decrypt the input
    decrypt(input, output);

    // Print the decrypted text
    printf("Decrypted text: %s\n", output);

    return 0;
}