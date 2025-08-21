//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define KEY_SIZE 26

void generate_key(char *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = 'A' + i; // Generate a basic alphabet key (A-Z)
    }
}

void encrypt(char *plaintext, char *ciphertext, char *key) {
    for (int i = 0; i < strlen(plaintext); i++) {
        if (plaintext[i] >= 'A' && plaintext[i] <= 'Z') {
            ciphertext[i] = key[plaintext[i] - 'A']; // Encrypt uppercase letters
        } else if (plaintext[i] >= 'a' && plaintext[i] <= 'z') {
            ciphertext[i] = key[plaintext[i] - 'a'] + 32; // Encrypt lowercase letters
        } else {
            ciphertext[i] = plaintext[i]; // Keep non-alphabetic characters unchanged
        }
    }
    ciphertext[strlen(plaintext)] = '\0'; // Null-terminate the ciphertext
}

void decrypt(char *ciphertext, char *plaintext, char *key) {
    for (int i = 0; i < strlen(ciphertext); i++) {
        if (ciphertext[i] >= 'A' && ciphertext[i] <= 'Z') {
            for (int j = 0; j < KEY_SIZE; j++) {
                if (ciphertext[i] == key[j]) {
                    plaintext[i] = 'A' + j; // Decrypt uppercase letters
                    break;
                }
            }
        } else if (ciphertext[i] >= 'a' && ciphertext[i] <= 'z') {
            for (int j = 0; j < KEY_SIZE; j++) {
                if (ciphertext[i] == key[j] + 32) {
                    plaintext[i] = 'a' + j; // Decrypt lowercase letters
                    break;
                }
            }
        } else {
            plaintext[i] = ciphertext[i]; // Keep non-alphabetic characters unchanged
        }
    }
    plaintext[strlen(ciphertext)] = '\0'; // Null-terminate the plaintext
}

void print_menu() {
    printf("Simple C Encryption Program\n");
    printf("1. Encrypt a message\n");
    printf("2. Decrypt a message\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

int main() {
    char key[KEY_SIZE];
    generate_key(key);

    char input[MAX_INPUT_SIZE];
    char output[MAX_INPUT_SIZE];
    int choice;

    while (1) {
        print_menu();
        scanf("%d", &choice);
        getchar(); // clear newline from input buffer

        switch (choice) {
            case 1:
                printf("Enter the message to encrypt: ");
                fgets(input, MAX_INPUT_SIZE, stdin);
                input[strcspn(input, "\n")] = 0; // Remove newline character
                encrypt(input, output, key);
                printf("Encrypted Message: %s\n", output);
                break;

            case 2:
                printf("Enter the message to decrypt: ");
                fgets(input, MAX_INPUT_SIZE, stdin);
                input[strcspn(input, "\n")] = 0; // Remove newline character
                decrypt(input, output, key);
                printf("Decrypted Message: %s\n", output);
                break;

            case 3:
                printf("Exiting program.\n");
                exit(0);

            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }

    return 0;
}