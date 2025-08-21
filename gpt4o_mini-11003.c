//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT_SIZE 256
#define KEY_SIZE 32

void generate_key(char *key, int size) {
    // Use current time to generate a pseudo-random key
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        key[i] = 'A' + rand() % 26; // Generates upper-case letters
    }
    key[size] = '\0'; // Null-terminate the string
}

void encrypt_decrypt(const char *input, char *output, const char *key) {
    size_t input_length = strlen(input);
    size_t key_length = strlen(key);
    
    for (size_t i = 0; i < input_length; i++) {
        output[i] = input[i] ^ key[i % key_length]; // XOR operation
    }
    output[input_length] = '\0'; // Null-terminate the output string
}

void clear_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {} // Clear input buffer
}

int main() {
    char key[KEY_SIZE + 1];
    char input[MAX_INPUT_SIZE];
    char encrypted[MAX_INPUT_SIZE];
    char decrypted[MAX_INPUT_SIZE];

    printf("Welcome to the Most Paranoid Encryption System!\n");

    // Generate a new key
    generate_key(key, KEY_SIZE);
    printf("Generated key (keep it secret!): %s\n", key);

    // Get user input
    printf("Enter your plaintext (max %d characters): ", MAX_INPUT_SIZE - 1);
    fgets(input, MAX_INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline from input

    // Encrypt the input
    encrypt_decrypt(input, encrypted, key);
    printf("Encrypted text: %s\n", encrypted);

    // Decrypt the encrypted text for validation
    encrypt_decrypt(encrypted, decrypted, key);
    printf("Decrypted text (for verification): %s\n", decrypted);

    // Clean up
    memset(key, 0, sizeof(key));
    memset(input, 0, sizeof(input));
    memset(encrypted, 0, sizeof(encrypted));
    memset(decrypted, 0, sizeof(decrypted));

    printf("Sensitive data has been erased from memory.\n");
    printf("Thank you for using our paranoid encryption system. Goodbye!\n");

    return 0;
}