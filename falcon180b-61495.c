//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 32
#define MAX_INPUT_SIZE 1024
#define MAX_OUTPUT_SIZE 1024

// Function to encrypt the input data using the key
void encrypt(char* input, char* key, char* output) {
    int i, j, k;
    char temp;

    // Initialize the key matrix
    char key_matrix[MAX_KEY_SIZE][MAX_KEY_SIZE];
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        for (j = 0; j < MAX_KEY_SIZE; j++) {
            key_matrix[i][j] = 'A';
        }
    }

    // Fill the key matrix with the key
    for (i = 0; i < strlen(key); i++) {
        key_matrix[i][0] = key[i];
    }

    // Encrypt the input data
    for (i = 0; i < strlen(input); i++) {
        j = 0;
        while (j < strlen(key)) {
            temp = input[i];
            input[i] = key_matrix[j][input[i] - 'A'];
            key_matrix[j][input[i] - 'A'] = temp;
            j++;
        }
    }

    // Copy the encrypted data to the output buffer
    for (i = 0; i < strlen(input); i++) {
        output[i] = input[i];
    }
}

// Function to decrypt the encrypted data using the key
void decrypt(char* input, char* key, char* output) {
    int i, j, k;
    char temp;

    // Initialize the key matrix
    char key_matrix[MAX_KEY_SIZE][MAX_KEY_SIZE];
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        for (j = 0; j < MAX_KEY_SIZE; j++) {
            key_matrix[i][j] = 'A';
        }
    }

    // Fill the key matrix with the key
    for (i = 0; i < strlen(key); i++) {
        key_matrix[i][0] = key[i];
    }

    // Decrypt the encrypted data
    for (i = 0; i < strlen(input); i++) {
        j = 0;
        while (j < strlen(key)) {
            temp = input[i];
            input[i] = key_matrix[j][input[i] - 'A'];
            key_matrix[j][input[i] - 'A'] = temp;
            j++;
        }
    }

    // Copy the decrypted data to the output buffer
    for (i = 0; i < strlen(input); i++) {
        output[i] = input[i];
    }
}

int main() {
    char input[MAX_INPUT_SIZE], key[MAX_KEY_SIZE], output[MAX_OUTPUT_SIZE];

    // Get the input data from the user
    printf("Enter the input data: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Get the encryption key from the user
    printf("Enter the encryption key: ");
    fgets(key, MAX_KEY_SIZE, stdin);

    // Encrypt the input data using the key
    encrypt(input, key, output);

    // Print the encrypted data
    printf("Encrypted data: %s\n", output);

    // Decrypt the encrypted data using the key
    decrypt(output, key, input);

    // Print the decrypted data
    printf("Decrypted data: %s\n", input);

    return 0;
}