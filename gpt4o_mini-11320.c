//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LEN 256

// Function to create the cipher mapping for the substitution cipher
void createCipher(char *cipher, const char *key) {
    for (int i = 0; i < 26; i++) {
        cipher[i] = key[i] + (key[i] >= 'a' ? -32 : 0); // Ensure uppercase letters
    }
}

// Function to encrypt the input string using the substitution cipher
void encrypt(const char *text, const char *cipher, char *output) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {
            int index = tolower(text[i]) - 'a';
            output[i] = cipher[index];
        } else {
            output[i] = text[i]; // Non-alphabetic characters remain unchanged
        }
    }
}

// Function to decrypt the input string using the substitution cipher
void decrypt(const char *text, const char *key, char *output) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {
            int index = strchr(key, tolower(text[i])) - key;
            output[i] = 'a' + index;
        } else {
            output[i] = text[i]; // Non-alphabetic characters remain unchanged
        }
    }
}

// Function to display the menu options
void displayMenu() {
    printf("====== Simple Substitution Cipher ======\n");
    printf("1. Encrypt a message\n");
    printf("2. Decrypt a message\n");
    printf("3. Exit\n");
    printf("=========================================\n");
}

// Main function to drive the program
int main() {
    char key[27] = "qwertyuiopasdfghjklzxcvbnm"; // Example substitution key
    char cipher[26];
    char text[MAX_LEN];
    char output[MAX_LEN];
    int choice;

    // Generate cipher based on the substitution key
    createCipher(cipher, key);

    while (1) {
        displayMenu();
        printf("Select an option (1-3): ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character after scanf

        switch (choice) {
            case 1:
                printf("Enter the message to encrypt: ");
                fgets(text, MAX_LEN, stdin);
                text[strcspn(text, "\n")] = 0; // Remove newline from input
                encrypt(text, cipher, output);
                printf("Encrypted message: %s\n", output);
                break;
            case 2:
                printf("Enter the message to decrypt: ");
                fgets(text, MAX_LEN, stdin);
                text[strcspn(text, "\n")] = 0; // Remove newline from input
                decrypt(text, key, output);
                printf("Decrypted message: %s\n", output);
                break;
            case 3:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please select again.\n");
        }
    }
    return 0;
}