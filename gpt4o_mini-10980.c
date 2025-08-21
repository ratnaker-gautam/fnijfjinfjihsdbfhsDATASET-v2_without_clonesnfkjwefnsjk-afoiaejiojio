//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 256
#define TABLE_SIZE 256

// Define a structure for the alien language mapping
typedef struct {
    char englishChar;
    char alienChar;
} LanguageMapping;

// Create a mapping of English characters to an alien language
LanguageMapping mapping[TABLE_SIZE] = {
    {'a', '@'}, {'b', '8'}, {'c', '('}, {'d', '|)'}, {'e', '3'},
    {'f', 'ph'}, {'g', '9'}, {'h', '#'}, {'i', '1'}, {'j', 'j'},
    {'k', 'k'}, {'l', '|'}, {'m', '^^'}, {'n', '7'}, {'o', '0'},
    {'p', 'p'}, {'q', 'q'}, {'r', '2'}, {'s', '5'}, {'t', '7'},
    {'u', 'u'}, {'v', 'v'}, {'w', 'w'}, {'x', 'x'}, {'y', '¥'},
    {'z', '2'}
};

// Initialize the mapping with a simple algorithm
void initializeMapping() {
    for (int i = 'a'; i <= 'z'; i++) {
        mapping[i].englishChar = i;
        mapping[i].alienChar = (i >= 'a' && i <= 'z') ? mapping[i - 'a'].alienChar : ' ';
    }
}

// Function to translate English text to alien language
void translateToAlien(const char *input, char *output) {
    while (*input) {
        if (*input >= 'a' && *input <= 'z') {
            // Find and replace the character with its alien equivalent
            output[strlen(output)] = mapping[*input].alienChar;
        } else if (*input >= 'A' && *input <= 'Z') {
            // Handle uppercase letters by converting them to lowercase
            char lower = *input + 32; // ASCII value conversion
            output[strlen(output)] = mapping[lower].alienChar;
        } else {
            // Keep other characters (like spaces, punctuation) unchanged
            output[strlen(output)] = *input;
        }
        input++;
    }
    output[strlen(output)] = '\0'; // Null-terminate the output string
}

// Function to display help information
void displayHelp() {
    printf("Alien Language Translator v1.0\n");
    printf("Usage: \n");
    printf("1. Enter a string that you wish to translate.\n");
    printf("2. The string will be converted to the alien language.\n");
    printf("3. Press Ctrl+C to exit.\n");
}

int main() {
    char input[MAX_INPUT];
    char output[MAX_INPUT];
    int runFlag = 1;

    // Initialize the alien language mapping
    initializeMapping();

    // Display help information
    displayHelp();

    while (runFlag) {
        printf("\nEnter your text to translate (max length %d): ", MAX_INPUT - 1);
        fgets(input, MAX_INPUT, stdin);
        
        // Remove the trailing newline character, if present
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            runFlag = 0; // Exit the loop if the user types 'exit'
            printf("Exiting Alien Language Translator. Goodbye!\n");
            break; // Exit the program
        }

        // Clear the output buffer and translate
        memset(output, 0, sizeof(output));
        translateToAlien(input, output);

        // Display the translated alien language text
        printf("Translated to Alien Language: %s\n", output);
    }

    return 0;
}