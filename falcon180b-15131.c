//Falcon-180B DATASET v1.0 Category: Encryption ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY "secret_key"
#define BLOCK_SIZE 8

// Function to encrypt the data
void encrypt(char* data, int data_len) {
    int i, j;
    char* key = KEY;
    int key_len = strlen(key);

    // XOR the data with the key
    for (i = 0; i < data_len; i++) {
        data[i] ^= key[i % key_len];
    }
}

// Function to decrypt the data
void decrypt(char* data, int data_len) {
    int i, j;
    char* key = KEY;
    int key_len = strlen(key);

    // XOR the data with the key
    for (i = 0; i < data_len; i++) {
        data[i] ^= key[i % key_len];
    }
}

// Function to pad the data to a multiple of BLOCK_SIZE
void pad(char* data, int* data_len) {
    int i = *data_len;
    while (i % BLOCK_SIZE!= 0) {
        data[i] = '\0';
        i++;
    }
    *data_len = i;
}

int main() {
    char input[1000];
    char output[1000];
    int input_len, output_len;

    // Get the input
    printf("Enter the input: ");
    fgets(input, 1000, stdin);
    input_len = strlen(input);

    // Pad the input
    pad(input, &input_len);

    // Encrypt the input
    encrypt(input, input_len);

    // Decrypt the input
    decrypt(input, input_len);

    // Output the result
    printf("Encrypted: %s\n", input);
    printf("Decrypted: %s\n", input);

    return 0;
}