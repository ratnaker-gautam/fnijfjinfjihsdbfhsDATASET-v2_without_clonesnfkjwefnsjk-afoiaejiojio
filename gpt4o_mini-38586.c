//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100
#define ALIEN_LANGUAGE_SIZE 100

// Function to convert a character to its alien equivalent
char translateCharToAlien(char ch) {
    // For simplicity, we can use a basic system of translation
    switch (tolower(ch)) {
        case 'a': return '4'; // translate 'a' to '4'
        case 'b': return '8'; // translate 'b' to '8'
        case 'e': return '3'; // translate 'e' to '3'
        case 'g': return '9'; // translate 'g' to '9'
        case 'i': return '!'; // translate 'i' to '!'
        case 'o': return '0'; // translate 'o' to '0'
        case 's': return '5'; // translate 's' to '5'
        case 't': return '7'; // translate 't' to '7'
        case 'z': return '2'; // translate 'z' to '2'
        default:  return ch;  // leave other characters unchanged
    }
}

// Function to translate a string into alien language
void translateToAlienLanguage(const char* input, char* output) {
    int i;
    int length = strlen(input);
    for (i = 0; i < length; i++) {
        output[i] = translateCharToAlien(input[i]);
    }
    output[length] = '\0'; // Null terminate the output string
}

// Function to handle user input and output the translation
void handleUserInput() {
    char input[MAX_INPUT_SIZE];
    char output[ALIEN_LANGUAGE_SIZE];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a string to translate (max %d characters):\n", MAX_INPUT_SIZE - 1);
    
    // Get the user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character at the end if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Translate to alien language
        translateToAlienLanguage(input, output);
        
        // Display the result
        printf("Translated to Alien Language: %s\n", output);
    } else {
        printf("Error reading input.\n");
    }
}

// Entry point of the program
int main() {
    handleUserInput();
    return 0;
}