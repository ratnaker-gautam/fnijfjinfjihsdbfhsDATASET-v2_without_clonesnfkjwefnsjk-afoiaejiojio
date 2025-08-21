//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ALPHABET_SIZE 26 // Number of letters in the English alphabet
#define MAX_TEXT_LENGTH 1024

// Function to create a random substitution key
void createKey(char *key) {
    int i;
    char alphabet[ALPHABET_SIZE] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char temp;

    // Initialize the key with the alphabet
    for (i = 0; i < ALPHABET_SIZE; i++) {
        key[i] = alphabet[i];
    }

    // Shuffle the key using Fisher-Yates algorithm
    for (i = ALPHABET_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        temp = key[i];
        key[i] = key[j];
        key[j] = temp;
    }
}

// Function to encrypt the input text
void encrypt(const char *input, char *output, const char *key) {
    for (int i = 0; input[i] != '\0'; i++) {
        char ch = input[i];
        
        if (ch >= 'A' && ch <= 'Z') {
            output[i] = key[ch - 'A'];
        } else if (ch >= 'a' && ch <= 'z') {
            output[i] = key[ch - 'a'] + 32; // Switch to lowercase in key
        } else {
            output[i] = ch; // Non-alphabetic characters stay the same
        }
    }
    output[strlen(input)] = '\0'; // Null-terminate the output string
}

// Function to decrypt the input text
void decrypt(const char *input, char *output, const char *key) {
    char reverseKey[ALPHABET_SIZE];
    
    // Create a reverse key for decryption
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (key[i] >= 'A' && key[i] <= 'Z') {
            reverseKey[key[i] - 'A'] = 'A' + i;
        } else {
            reverseKey[key[i] - 'a'] = 'a' + i;
        }
    }

    for (int i = 0; input[i] != '\0'; i++) {
        char ch = input[i];

        if (ch >= 'A' && ch <= 'Z') {
            output[i] = reverseKey[ch - 'A'];
        } else if (ch >= 'a' && ch <= 'z') {
            output[i] = reverseKey[ch - 'a'] + 32; // Maintain lowercase
        } else {
            output[i] = ch; // Non-alphabetic characters stay the same
        }
    }
    output[strlen(input)] = '\0'; // Null-terminate the output string
}

int main() {
    srand(time(NULL)); // Seed random number generator

    char key[ALPHABET_SIZE];
    createKey(key); // Generate a random substitution key

    char input[MAX_TEXT_LENGTH];
    char encrypted[MAX_TEXT_LENGTH];
    char decrypted[MAX_TEXT_LENGTH];

    // Get user input
    printf("Enter text to encrypt (max 1023 characters): ");
    fgets(input, MAX_TEXT_LENGTH, stdin);
    
    // Remove newline character from input
    input[strcspn(input, "\n")] = 0;  

    printf("Original Text: %s\n", input);

    // Encrypt the input
    encrypt(input, encrypted, key);
    printf("Encrypted Text: %s\n", encrypted);

    // Decrypt the text
    decrypt(encrypted, decrypted, key);
    printf("Decrypted Text: %s\n", decrypted);

    // Display the key used for encryption
    printf("Substitution Key: ");
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        printf("%c ", key[i]);
    }
    printf("\n");

    return 0;
}