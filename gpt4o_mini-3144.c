//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 256
#define OFFSET 3 // Simple Caesar cipher with a shift of 3

// Function declarations
void encrypt(char *plaintext, char *ciphertext);
void decrypt(char *ciphertext, char *plaintext);
void printASCIIValues(char *text);

int main() {
    char plaintext[MAX_LENGTH];
    char ciphertext[MAX_LENGTH];
    
    // Welcome message
    printf("Welcome to the Funny C Cryptography Implementation!\n");
    printf("-----------------------------------------------------\n");
    
    // Get user input
    printf("Please enter a secret message to encrypt: ");
    fgets(plaintext, sizeof(plaintext), stdin);
    plaintext[strcspn(plaintext, "\n")] = '\0'; // Remove newline character
    
    // Encrypt the message
    encrypt(plaintext, ciphertext);
    printf("Your secret (encrypted) message is: %s\n", ciphertext);

    // Show ASCII values for comic relief
    printASCIIValues(ciphertext);
    
    // Decrypt the message
    char decrypted[MAX_LENGTH];
    decrypt(ciphertext, decrypted);
    printf("Just to show off, here's your original message back: %s\n", decrypted);
    
    // Keep the party going
    printf("-----------------------------------------------------\n");
    printf("Remember, this is all in good fun. Go encrypt something else!\n");
    
    return 0;
}

// Simple Caesar cipher encryption
void encrypt(char *plaintext, char *ciphertext) {
    int i;
    for (i = 0; plaintext[i] != '\0' && i < MAX_LENGTH; i++) {
        // Shift letters and leave other characters unchanged
        if (plaintext[i] >= 'a' && plaintext[i] <= 'z') {
            ciphertext[i] = (plaintext[i] - 'a' + OFFSET) % 26 + 'a';
        } else if (plaintext[i] >= 'A' && plaintext[i] <= 'Z') {
            ciphertext[i] = (plaintext[i] - 'A' + OFFSET) % 26 + 'A';
        } else {
            ciphertext[i] = plaintext[i]; // Non-alphabetic characters are unchanged
        }
    }
    ciphertext[i] = '\0'; // Null-terminate the string
}

// Simple Caesar cipher decryption
void decrypt(char *ciphertext, char *plaintext) {
    int i;
    for (i = 0; ciphertext[i] != '\0' && i < MAX_LENGTH; i++) {
        // Reverse the shift for letters and leave other characters unchanged
        if (ciphertext[i] >= 'a' && ciphertext[i] <= 'z') {
            plaintext[i] = (ciphertext[i] - 'a' - OFFSET + 26) % 26 + 'a';
        } else if (ciphertext[i] >= 'A' && ciphertext[i] <= 'Z') {
            plaintext[i] = (ciphertext[i] - 'A' - OFFSET + 26) % 26 + 'A';
        } else {
            plaintext[i] = ciphertext[i]; // Non-alphabetic characters are unchanged
        }
    }
    plaintext[i] = '\0'; // Null-terminate the string
}

// Print ASCII values in a funny way
void printASCIIValues(char *text) {
    printf("Here's what your encrypted message looks like in ASCII:\n");
    for (int i = 0; text[i] != '\0'; i++) {
        printf("'%c' -> %d", text[i], (int)text[i]);
        if (text[i + 1] != '\0') {
            printf(", ");
        }
    }
    printf("\nNow you can see how the characters have ascended to the ASCII heavens!\n");
}