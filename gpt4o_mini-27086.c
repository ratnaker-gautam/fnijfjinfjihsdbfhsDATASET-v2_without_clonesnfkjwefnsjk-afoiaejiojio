//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

// Function to convert a single character to Cat Language
char toCatLanguage(char ch) {
    switch(ch) {
        case 'a': return 'm';
        case 'A': return 'M';
        case 'e': return 'n';
        case 'E': return 'N';
        case 'i': return 'r';
        case 'I': return 'R';
        case 'o': return 'p';
        case 'O': return 'P';
        case 'u': return 's';
        case 'U': return 'S';
        default: return ch; // No change for characters not defined
    }
}

// Function to translate a given string into Cat Language
void translateToCatLanguage(const char *input, char *output) {
    int i = 0;
    while (input[i] != '\0' && i < BUFFER_SIZE - 1) {
        output[i] = toCatLanguage(input[i]);
        i++;
    }
    output[i] = '\0'; // Null terminate the output string
}

// Function to read input from the user
void getInput(char *input) {
    printf("Enter English text to translate into Cat Language: ");
    fgets(input, BUFFER_SIZE, stdin);
    
    // Remove newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
}

// Function to display the translated string
void displayTranslation(const char *translation) {
    printf("Translated to Cat Language: %s\n", translation);
}

// Main function
int main() {
    char input[BUFFER_SIZE];
    char translation[BUFFER_SIZE];

    // Get user input
    getInput(input);

    // Translate the input to Cat Language
    translateToCatLanguage(input, translation);

    // Display the resulting translation
    displayTranslation(translation);

    return 0;
}