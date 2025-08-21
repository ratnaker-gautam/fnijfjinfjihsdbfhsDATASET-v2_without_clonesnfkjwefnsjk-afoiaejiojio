//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to translate a single character to Cat Language
char translateCharToCat(char c) {
    switch (c) {
        case 'a': return 'm'; // Cat sound for 'a'
        case 'e': return 'n'; // Cat sound for 'e'
        case 'i': return 'o'; // Cat sound for 'i'
        case 'o': return 'p'; // Cat sound for 'o'
        case 'u': return 'q'; // Cat sound for 'u'
        default: return c; // Leave others unchanged
    }
}

// Recursive function to translate a string to Cat Language
void translateStringToCat(const char *input, char *output, int index) {
    // Base case: When we reach the end of the input string
    if (input[index] == '\0') {
        output[index] = '\0'; // Null-terminate the output string
        return;
    }
    
    // Translate the current character
    output[index] = translateCharToCat(input[index]);
    
    // Recursive call for the next character
    translateStringToCat(input, output, index + 1);
}

// Function to handle user input and initiate translation
void handleInputAndTranslate() {
    char input[256]; // Input buffer
    char output[256]; // Output buffer for translated Cat Language

    printf("Enter a string to translate to Cat Language (up to 255 characters):\n");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character at the end of the input string
    input[strcspn(input, "\n")] = '\0';
    
    // Start the translation process
    translateStringToCat(input, output, 0);
    
    // Output the translated string
    printf("Translated to Cat Language: %s\n", output);
}

int main() {
    printf("Welcome to the Cat Language Translator!\n");
    handleInputAndTranslate();
    return 0;
}