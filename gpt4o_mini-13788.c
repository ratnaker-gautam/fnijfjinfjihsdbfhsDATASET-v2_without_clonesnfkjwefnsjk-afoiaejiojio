//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function prototypes
void translateToAlien(const char *input, char *output);
void encryptCharacter(char c, char *encryptedChar);
void printAlienTranslation(const char *input, const char *output);

int main() {
    char input[MAX_INPUT_SIZE];
    char alienTranslation[MAX_INPUT_SIZE * 2];  // Buffer for translation (worst-case doubled)

    printf("Welcome to the C Alien Language Translator.\n");
    printf("Please enter a string in English (max 255 characters):\n");

    // Get user input
    fgets(input, sizeof(input), stdin);
    // Remove newline character
    input[strcspn(input, "\n")] = 0;

    // Translate to alien language
    translateToAlien(input, alienTranslation);

    // Print the translation
    printAlienTranslation(input, alienTranslation);

    return 0;
}

// Function to translate the English input to the alien language
void translateToAlien(const char *input, char *output) {
    size_t len = strlen(input);
    size_t outIndex = 0;

    for (size_t i = 0; i < len; i++) {
        char temp[3] = {0}; // Buffer to hold the encrypted character
        encryptCharacter(input[i], temp);
        // Append the encrypted character to the output
        if (temp[0] != '\0') {
            output[outIndex++] = temp[0];
            if (temp[1] != '\0') {
                output[outIndex++] = temp[1];
            }
        }
    }
    output[outIndex] = '\0'; // Null-terminate the output string
}

// Function to encrypt a character into "alien" format
void encryptCharacter(char c, char *encryptedChar) {
    // Example encryption rules; these can be modified for creativity.
    if (isalpha(c)) {
        c = tolower(c);
        // Simple shifting for alien letters
        switch (c) {
            case 'a': strcpy(encryptedChar, "Qw"); break; // Example "A"
            case 'e': strcpy(encryptedChar, "Xy"); break; // Example "E"
            case 'i': strcpy(encryptedChar, "Kz"); break; // Example "I"
            case 'o': strcpy(encryptedChar, "Lp"); break; // Example "O"
            case 'u': strcpy(encryptedChar, "Zs"); break; // Example "U"
            default:
                encryptedChar[0] = c; // Default case to reuse the character
                encryptedChar[1] = '\0'; // Null-terminate
                break;
        }
    } else {
        // Non-alphabetic characters remain unchanged
        encryptedChar[0] = c;
        encryptedChar[1] = '\0';  // Null-terminate
    }
}

// Function to print the original input and its translation
void printAlienTranslation(const char *input, const char *output) {
    printf("\n--- Translation Results ---\n");
    printf("Original: %s\n", input);
    printf("Alien:    %s\n", output);
    printf("--- End of Translation ---\n");
}