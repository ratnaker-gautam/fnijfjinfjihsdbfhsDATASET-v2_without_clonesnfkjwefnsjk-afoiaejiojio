//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function prototypes
void toAlienLanguage(const char *input, char *output);
char replaceCharacter(char original);

// Main function to handle user input and output
int main() {
    char input[MAX_INPUT_SIZE];
    char output[MAX_INPUT_SIZE];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter a sentence in English (max 255 characters):\n");
    
    // Get user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if it exists
        size_t length = strlen(input);
        if (length > 0 && input[length - 1] == '\n') {
            input[length - 1] = '\0';
        }

        // Translate to alien language
        toAlienLanguage(input, output);
        
        // Output the translated string
        printf("Translated to Alien Language: %s\n", output);
    } else {
        printf("Input error!\n");
        return 1;
    }

    return 0;
}

// Function to convert English text to Alien language
void toAlienLanguage(const char *input, char *output) {
    // Temporary variable to hold the translated string
    int len = strlen(input);
    int j = 0;

    // Loop through each character in the input string
    for (int i = len - 1; i >= 0; i--) {
        // Replace the character and store in output
        output[j++] = replaceCharacter(input[i]);
    }
    // Null-terminate the output string
    output[j] = '\0';
}

// Function to replace a character with an alien equivalent
char replaceCharacter(char original) {
    switch (tolower(original)) {
        case 'a': return 'z';
        case 'b': return 'y';
        case 'c': return 'x';
        case 'd': return 'w';
        case 'e': return 'v';
        case 'f': return 'u';
        case 'g': return 't';
        case 'h': return 's';
        case 'i': return 'r';
        case 'j': return 'q';
        case 'k': return 'p';
        case 'l': return 'o';
        case 'm': return 'n';
        case 'n': return 'm';
        case 'o': return 'l';
        case 'p': return 'k';
        case 'q': return 'j';
        case 'r': return 'i';
        case 's': return 'h';
        case 't': return 'g';
        case 'u': return 'f';
        case 'v': return 'e';
        case 'w': return 'd';
        case 'x': return 'c';
        case 'y': return 'b';
        case 'z': return 'a';
        default: return original; // Non-alphabetic characters remain unchanged
    }
}