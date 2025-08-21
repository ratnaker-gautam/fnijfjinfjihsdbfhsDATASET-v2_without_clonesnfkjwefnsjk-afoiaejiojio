//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1024
#define KEY_LENGTH 256 // Extended key length for better encryption

void print_menu() {
    printf("=== C Encryption Program ===\n");
    printf("1. Encrypt Text\n");
    printf("2. Decrypt Text\n");
    printf("3. Exit\n");
    printf("===========================\n");
}

void generate_key(char *key, int length) {
    for (int i = 0; i < length; i++) {
        // Generate a simple key from characters in the ASCII range
        key[i] = (char)((i % 95) + 32); // Printable ASCII characters
    }
}

void encrypt(const char *plaintext, const char *key, char *ciphertext) {
    size_t text_length = strlen(plaintext);
    for (size_t i = 0; i < text_length; i++) {
        ciphertext[i] = plaintext[i] ^ key[i % KEY_LENGTH];
    }
    ciphertext[text_length] = '\0'; // Null terminate the ciphertext
}

void decrypt(const char *ciphertext, const char *key, char *plaintext) {
    size_t text_length = strlen(ciphertext);
    for (size_t i = 0; i < text_length; i++) {
        plaintext[i] = ciphertext[i] ^ key[i % KEY_LENGTH];
    }
    plaintext[text_length] = '\0'; // Null terminate the plaintext
}

int main() {
    char plaintext[MAX_TEXT_LENGTH];
    char ciphertext[MAX_TEXT_LENGTH];
    char decrypted_text[MAX_TEXT_LENGTH];
    char key[KEY_LENGTH];
    int choice;

    generate_key(key, KEY_LENGTH); // Generate the encryption key

    while (1) {
        print_menu();
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character left by scanf

        switch (choice) {
            case 1: // Encrypt text
                printf("Enter text to encrypt: ");
                fgets(plaintext, sizeof(plaintext), stdin);
                plaintext[strcspn(plaintext, "\n")] = 0; // Remove trailing newline
                encrypt(plaintext, key, ciphertext);
                printf("Encrypted text: %s\n", ciphertext);
                break;

            case 2: // Decrypt text
                printf("Enter text to decrypt: ");
                fgets(ciphertext, sizeof(ciphertext), stdin);
                ciphertext[strcspn(ciphertext, "\n")] = 0; // Remove trailing newline
                decrypt(ciphertext, key, decrypted_text);
                printf("Decrypted text: %s\n", decrypted_text);
                break;

            case 3: // Exit
                printf("Exiting the program.\n");
                exit(0);
                break;

            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}