//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 1000
#define MAX_TRANSLATED_LENGTH 1500

// Function to translate English to Cat Language
void translateToCatLanguage(const char *input, char *translated) {
    int i, j = 0;
    for (i = 0; input[i] != '\0'; i++) {
        char c = input[i];
        // Check if the current character is a vowel
        switch(c) {
            case 'a': 
            case 'A':
            case 'e': 
            case 'E':
            case 'i': 
            case 'I':
            case 'o': 
            case 'O':
            case 'u': 
            case 'U':
                // Replace the vowel with "meow"
                translated[j++] = 'm';
                translated[j++] = 'e';
                translated[j++] = 'o';
                translated[j++] = 'w';
                translated[j++] = ' ';
                break;
            default:
                translated[j++] = c; // Keep consonants and spaces as is
                break;
        }
    }
    translated[j] = '\0'; // Null-terminate the translated string
}

// Helper function to read input from the user
void getInput(char *input) {
    printf("Enter a sentence in English (max 1000 characters): ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    // Remove newline character if it exists
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char translated[MAX_TRANSLATED_LENGTH];

    // Get user input
    getInput(input);

    // Translate to Cat Language
    translateToCatLanguage(input, translated);

    // Output the translated text
    printf("Translated to Cat Language: %s\n", translated);

    return 0;
}