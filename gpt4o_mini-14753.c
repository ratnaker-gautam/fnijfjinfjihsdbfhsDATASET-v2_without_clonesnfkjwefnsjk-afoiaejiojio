//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGE_LENGTH 256
#define SHIFT_AMOUNT 4

void encrypt(char *message, char *encrypted_message) {
    for (int i = 0; i < strlen(message); i++) {
        // Only encrypt alphabetic characters
        if ((message[i] >= 'A' && message[i] <= 'Z')) {
            encrypted_message[i] = ((message[i] - 'A' + SHIFT_AMOUNT) % 26) + 'A';
        } else if ((message[i] >= 'a' && message[i] <= 'z')) {
            encrypted_message[i] = ((message[i] - 'a' + SHIFT_AMOUNT) % 26) + 'a';
        } else {
            // Non-alphabetic characters remain the same
            encrypted_message[i] = message[i];
        }
    }
    encrypted_message[strlen(message)] = '\0'; // Null-terminate the encrypted string
}

void decrypt(char *encrypted_message, char *decrypted_message) {
    for (int i = 0; i < strlen(encrypted_message); i++) {
        // Only decrypt alphabetic characters
        if ((encrypted_message[i] >= 'A' && encrypted_message[i] <= 'Z')) {
            decrypted_message[i] = ((encrypted_message[i] - 'A' - SHIFT_AMOUNT + 26) % 26) + 'A';
        } else if ((encrypted_message[i] >= 'a' && encrypted_message[i] <= 'z')) {
            decrypted_message[i] = ((encrypted_message[i] - 'a' - SHIFT_AMOUNT + 26) % 26) + 'a';
        } else {
            // Non-alphabetic characters remain the same
            decrypted_message[i] = encrypted_message[i];
        }
    }
    decrypted_message[strlen(encrypted_message)] = '\0'; // Null-terminate the decrypted string
}

void display_instructions() {
    printf("===== Post-Apocalyptic Cipher Program =====\n");
    printf("1. Enter your message to be encrypted or decrypted.\n");
    printf("2. Use letters to hide your secrets from the marauders.\n");
    printf("3. Non-alphabetic characters are preserved.\n");
    printf("=============================================\n");
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
    char decrypted_message[MAX_MESSAGE_LENGTH];
    char choice;

    display_instructions();

    while (1) {
        printf("\nChoose option (e for encrypt, d for decrypt, q to quit): ");
        choice = getchar();
        getchar(); // Consume newline character
        
        if (choice == 'q') {
            printf("The secrets will remain with you, survivor. Farewell!\n");
            break;
        }

        printf("Enter your message (max 255 characters): ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = 0; // Remove newline character

        if (choice == 'e') {
            encrypt(message, encrypted_message);
            printf("Encrypted Message: %s\n", encrypted_message);
        } else if (choice == 'd') {
            decrypt(message, decrypted_message);
            printf("Decrypted Message: %s\n", decrypted_message);
        } else {
            printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}