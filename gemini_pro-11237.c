//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the encryption key
#define ENCRYPTION_KEY "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789"

// Function to encrypt a string
char *encrypt(char *plaintext) {
    // Allocate memory for the ciphertext
    char *ciphertext = malloc(strlen(plaintext) + 1);

    // Encrypt each character in the plaintext
    for (int i = 0; i < strlen(plaintext); i++) {
        // Get the index of the character in the encryption key
        int index = strcspn(ENCRYPTION_KEY, plaintext + i);

        // Encrypt the character by shifting it to the right by the index
        ciphertext[i] = ENCRYPTION_KEY[(index + strlen(ENCRYPTION_KEY)) % strlen(ENCRYPTION_KEY)];
    }

    // Terminate the ciphertext with a null character
    ciphertext[strlen(plaintext)] = '\0';

    // Return the ciphertext
    return ciphertext;
}

// Function to decrypt a string
char *decrypt(char *ciphertext) {
    // Allocate memory for the plaintext
    char *plaintext = malloc(strlen(ciphertext) + 1);

    // Decrypt each character in the ciphertext
    for (int i = 0; i < strlen(ciphertext); i++) {
        // Get the index of the character in the encryption key
        int index = strcspn(ENCRYPTION_KEY, ciphertext + i);

        // Decrypt the character by shifting it to the left by the index
        plaintext[i] = ENCRYPTION_KEY[(index - strlen(ENCRYPTION_KEY)) % strlen(ENCRYPTION_KEY)];
    }

    // Terminate the plaintext with a null character
    plaintext[strlen(ciphertext)] = '\0';

    // Return the plaintext
    return plaintext;
}

// Main function
int main() {
    // Get the plaintext from the user
    char plaintext[] = "Hello, world!";

    // Encrypt the plaintext
    char *ciphertext = encrypt(plaintext);

    // Print the ciphertext
    printf("Ciphertext: %s\n", ciphertext);

    // Decrypt the ciphertext
    char *decrypted_plaintext = decrypt(ciphertext);

    // Print the decrypted plaintext
    printf("Decrypted plaintext: %s\n", decrypted_plaintext);

    // Free the allocated memory
    free(ciphertext);
    free(decrypted_plaintext);

    return 0;
}