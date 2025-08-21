//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024
#define ENCRYPTION_KEY 7

void encrypt(char *input, char *output) {
    while (*input) {
        // Only encrypt alphabetic characters
        if (isalpha(*input)) {
            char offset = isupper(*input) ? 'A' : 'a';
            // Shift character by the encryption key while wrapping around
            *output = ((*input - offset + ENCRYPTION_KEY) % 26) + offset;
        } else {
            // Non-alphabetic characters remain unchanged
            *output = *input;
        }
        input++;
        output++;
    }
    // Null-terminate the output string
    *output = '\0';
}

void decrypt(char *input, char *output) {
    while (*input) {
        // Only decrypt alphabetic characters
        if (isalpha(*input)) {
            char offset = isupper(*input) ? 'A' : 'a';
            // Shift character back by the encryption key while wrapping around
            *output = ((*input - offset - ENCRYPTION_KEY + 26) % 26) + offset;
        } else {
            // Non-alphabetic characters remain unchanged
            *output = *input;
        }
        input++;
        output++;
    }
    // Null-terminate the output string
    *output = '\0';
}

int main() {
    char original[MAX_INPUT_SIZE];
    char encrypted[MAX_INPUT_SIZE];
    char decrypted[MAX_INPUT_SIZE];
    
    printf("Welcome to the paranoid encryption tool!\n");
    printf("Please enter the text you wish to encrypt (max %d characters):\n", MAX_INPUT_SIZE - 1);
    
    if (fgets(original, sizeof(original), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }
    
    // Remove newline character from input
    original[strcspn(original, "\n")] = 0;

    // Encrypt the input
    encrypt(original, encrypted);
    printf("\nEncrypted text: %s\n", encrypted);

    // Decrypt the text
    decrypt(encrypted, decrypted);
    printf("\nDecrypted text: %s\n", decrypted);

    // Paranoid checks to ensure the integrity
    if (strcmp(original, decrypted) == 0) {
        printf("\nIntegrity Check Passed: The decrypted text matches the original.\n");
    } else {
        printf("\nIntegrity Check Failed: The decrypted text does not match the original.\n");
    }

    // Cleanse sensitive variables
    memset(original, 0, sizeof(original));
    memset(encrypted, 0, sizeof(encrypted));
    memset(decrypted, 0, sizeof(decrypted));
    
    printf("\nExiting paranoid encryption tool securely. Goodbye!\n");
    return EXIT_SUCCESS;
}