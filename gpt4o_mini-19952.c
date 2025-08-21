//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function prototypes
void toAlienLanguage(const char *english, char *alien);
void printTranslation(const char *english, const char *alien);

// Mapping English letters to an alien language
char translateChar(char ch) {
    // Alphabet mapping (A=Z, B=Y, C=X, etc.)
    if (isalpha(ch)) {
        if (isupper(ch)) {
            return 'Z' - (ch - 'A');
        } else {
            return 'z' - (ch - 'a');
        }
    }
    return ch; // Non-alphabet characters remain unchanged
}

// Convert English string to Alien Language
void toAlienLanguage(const char *english, char *alien) {
    int i;
    for (i = 0; english[i] != '\0' && i < MAX_LENGTH - 1; i++) {
        alien[i] = translateChar(english[i]);
    }
    alien[i] = '\0'; // Null terminate the string
}

// Print the translation
void printTranslation(const char *english, const char *alien) {
    printf("Original English: %s\n", english);
    printf("Translated Alien: %s\n", alien);
    printf("\nThank you for using this translation program! Enjoy your journeys across the cosmos!\n");
}

int main() {
    char english[MAX_LENGTH];
    char alien[MAX_LENGTH];

    printf("Welcome to the Grateful Alien Language Translator!\n");
    printf("Please enter a phrase in English: ");
    
    // Get user input
    fgets(english, sizeof(english), stdin);
    
    // Remove newline character if present
    english[strcspn(english, "\n")] = '\0';

    // Translating to Alien Language
    toAlienLanguage(english, alien);
    
    // Print the result
    printTranslation(english, alien);
    
    return 0;
}