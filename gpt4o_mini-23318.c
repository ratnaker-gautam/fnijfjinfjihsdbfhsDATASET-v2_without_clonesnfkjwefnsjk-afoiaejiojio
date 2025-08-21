//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_SIZE 256
#define ALIEN_CHARSET_SIZE 26

// Alien language character mapping for each English letter
char alienMapping[ALIEN_CHARSET_SIZE];

void initializeAlienMapping() {
    // Initialize the alien mapping with arbitrary characters
    for (int i = 0; i < ALIEN_CHARSET_SIZE; i++) {
        alienMapping[i] = '¡' + (i % 94); // map A-Z to symbols
    }
}

char translateChar(char c) {
    // Translate a single character using the alien mapping
    if (c >= 'a' && c <= 'z') {
        return alienMapping[c - 'a'];
    } else if (c >= 'A' && c <= 'Z') {
        return alienMapping[c - 'A'];
    } else {
        return c; // Non-alpha characters remain unchanged
    }
}

void translateToAlien(const char *input, char *output) {
    // Translate the entire input string to alien language
    int length = strlen(input);
    for (int i = 0; i < length; i++) {
        output[i] = translateChar(input[i]);
    }
    output[length] = '\0'; // Null terminate the output string
}

void printInstructions() {
    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English, and I will translate it into alien language:\n");
    printf("Type 'exit' to quit the program.\n\n");
}

int main() {
    char input[MAX_INPUT_SIZE];
    char translated[MAX_INPUT_SIZE];

    initializeAlienMapping();
    printInstructions();

    while (1) {
        printf("You: ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character from the input string
        input[strcspn(input, "\n")] = '\0';
        
        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Translator. Farewell, Earthling!\n");
            break;
        }

        translateToAlien(input, translated);
        printf("Alien: %s\n", translated);
    }

    return 0;
}