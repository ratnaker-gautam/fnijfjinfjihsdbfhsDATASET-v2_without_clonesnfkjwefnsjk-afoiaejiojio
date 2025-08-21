//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16
#define MAX_INPUT 256

// Generating a random key for encryption
void generate_key(char *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = 'A' + (rand() % 26);  // Random characters from 'A' to 'Z'
    }
    key[KEY_SIZE] = '\0';  // Null-terminate the string
}

// Simple XOR Encryption
void encrypt(const char *plain_text, const char *key, char *cipher_text) {
    int length = strlen(plain_text);
    for (int i = 0; i < length; i++) {
        cipher_text[i] = plain_text[i] ^ key[i % KEY_SIZE];  // XOR with key
    }
    cipher_text[length] = '\0';  // Null-terminate the string
}

// Simple XOR Decryption
void decrypt(const char *cipher_text, const char *key, char *plain_text) {
    int length = strlen(cipher_text);
    for (int i = 0; i < length; i++) {
        plain_text[i] = cipher_text[i] ^ key[i % KEY_SIZE];  // XOR with key
    }
    plain_text[length] = '\0';  // Null-terminate the string
}

// Display menu options
void display_menu() {
    printf("\n--- Futuristic Cryptography System ---\n");
    printf("1. Encrypt a message\n");
    printf("2. Decrypt a message\n");
    printf("3. Generate a new encryption key\n");
    printf("4. Exit\n");
    printf("--------------------------------------\n");
}

int main() {
    srand(time(NULL));  // Seed random number generator
    char key[KEY_SIZE + 1]; // Encryption key
    char plain_text[MAX_INPUT]; // Original message
    char cipher_text[MAX_INPUT]; // Encrypted message
    char decrypted_text[MAX_INPUT]; // Decrypted message
    int choice;

    generate_key(key); // Generate initial key
    printf("A new encryption key has been generated: %s\n", key);

    while (1) {
        display_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume the newline after reading choice

        switch (choice) {
            case 1:
                printf("Enter the message to encrypt: ");
                fgets(plain_text, MAX_INPUT, stdin);
                plain_text[strcspn(plain_text, "\n")] = 0; // Remove newline
                encrypt(plain_text, key, cipher_text);
                printf("Encrypted message: %s\n", cipher_text);
                break;

            case 2:
                printf("Enter the message to decrypt: ");
                fgets(cipher_text, MAX_INPUT, stdin);
                cipher_text[strcspn(cipher_text, "\n")] = 0; // Remove newline
                decrypt(cipher_text, key, decrypted_text);
                printf("Decrypted message: %s\n", decrypted_text);
                break;

            case 3:
                generate_key(key); // Generate a new key
                printf("A new encryption key has been generated: %s\n", key);
                break;

            case 4:
                printf("Exiting the program. Stay secure!\n");
                exit(0);

            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;  // Program should never reach here due to the infinite loop
}