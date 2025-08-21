//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGE_LENGTH 256

// Function to encrypt the message using Caesar Cipher
void encrypt(char *message, int shift) {
    while (*message) {
        // Encrypt uppercase letters
        if (*message >= 'A' && *message <= 'Z') {
            *message = ((*message - 'A' + shift) % 26) + 'A';
        }
        // Encrypt lowercase letters
        else if (*message >= 'a' && *message <= 'z') {
            *message = ((*message - 'a' + shift) % 26) + 'a';
        }
        message++;
    }
}

// Function to decrypt the message using Caesar Cipher
void decrypt(char *message, int shift) {
    while (*message) {
        // Decrypt uppercase letters
        if (*message >= 'A' && *message <= 'Z') {
            *message = ((*message - 'A' - shift + 26) % 26) + 'A';
        }
        // Decrypt lowercase letters
        else if (*message >= 'a' && *message <= 'z') {
            *message = ((*message - 'a' - shift + 26) % 26) + 'a';
        }
        message++;
    }
}

// Function to display the love letter
void displayLoveLetter(const char *from, const char *to, const char *message) {
    printf("Dearest %s,\n", to);
    printf("From: %s\n", from);
    printf("Your secret message:\n");
    printf("\"%s\"\n", message);
    printf("Yours forever,\n");
    printf("%s\n", from);
}

// Main function where the tragedy unfolds
int main() {
    char message[MAX_MESSAGE_LENGTH];
    char from[] = "Romeo";
    char to[] = "Juliet";
    
    printf("Enter your secret message (max 255 characters): ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    
    // Remove newline character if present
    size_t len = strlen(message);
    if (len > 0 && message[len - 1] == '\n') {
        message[len - 1] = '\0';
    }

    // Shift key for the encryption (a secret known only to the duo)
    int shift = 3;
    printf("\nEncrypting the message...\n");
    encrypt(message, shift);
    displayLoveLetter(from, to, message);

    printf("\nDecrypting the message back...\n");
    decrypt(message, shift);
    displayLoveLetter(to, from, message);

    return 0;
}