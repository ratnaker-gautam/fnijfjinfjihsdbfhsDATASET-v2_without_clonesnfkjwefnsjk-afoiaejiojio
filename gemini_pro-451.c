//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

void encrypt(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext);
void decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext);

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random key
    unsigned char key[KEY_SIZE];
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }

    // Get the plaintext from the user
    char plaintext[1024];
    printf("Enter the plaintext: ");
    scanf("%s", plaintext);

    // Convert the plaintext to an array of bytes
    unsigned char *plaintext_bytes = (unsigned char *)malloc(strlen(plaintext) + 1);
    strcpy((char *)plaintext_bytes, plaintext);

    // Encrypt the plaintext
    unsigned char ciphertext[1024];
    encrypt(plaintext_bytes, key, ciphertext);

    // Convert the ciphertext to a string
    char ciphertext_string[1024];
    strcpy(ciphertext_string, (char *)ciphertext);

    // Print the ciphertext
    printf("Ciphertext: %s\n", ciphertext_string);

    // Decrypt the ciphertext
    unsigned char decrypted_plaintext[1024];
    decrypt(ciphertext, key, decrypted_plaintext);

    // Convert the decrypted plaintext to a string
    char decrypted_plaintext_string[1024];
    strcpy(decrypted_plaintext_string, (char *)decrypted_plaintext);

    // Print the decrypted plaintext
    printf("Decrypted plaintext: %s\n", decrypted_plaintext_string);

    return 0;
}

void encrypt(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext) {
    // Get the length of the plaintext
    int plaintext_length = strlen((char *)plaintext);

    // Pad the plaintext with zeros
    for (int i = plaintext_length; i < BLOCK_SIZE; i++) {
        plaintext[i] = 0;
    }

    // Create an array to store the ciphertext
    unsigned char *ciphertext_block = (unsigned char *)malloc(BLOCK_SIZE);

    // Encrypt each block of the plaintext
    for (int i = 0; i < plaintext_length; i += BLOCK_SIZE) {
        // XOR the plaintext block with the key
        for (int j = 0; j < BLOCK_SIZE; j++) {
            ciphertext_block[j] = plaintext[i + j] ^ key[j];
        }

        // Copy the ciphertext block to the ciphertext array
        memcpy(ciphertext + i, ciphertext_block, BLOCK_SIZE);
    }

    // Free the ciphertext block array
    free(ciphertext_block);
}

void decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext) {
    // Get the length of the ciphertext
    int ciphertext_length = strlen((char *)ciphertext);

    // Create an array to store the plaintext
    unsigned char *plaintext_block = (unsigned char *)malloc(BLOCK_SIZE);

    // Decrypt each block of the ciphertext
    for (int i = 0; i < ciphertext_length; i += BLOCK_SIZE) {
        // XOR the ciphertext block with the key
        for (int j = 0; j < BLOCK_SIZE; j++) {
            plaintext_block[j] = ciphertext[i + j] ^ key[j];
        }

        // Copy the plaintext block to the plaintext array
        memcpy(plaintext + i, plaintext_block, BLOCK_SIZE);
    }

    // Free the plaintext block array
    free(plaintext_block);
}