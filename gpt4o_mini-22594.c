//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define MAX_OUTPUT 512

// Alien phrases mapped to English
const char* alienDictionary[][2] = {
    {"hello", "glorp"},
    {"world", "zarnak"},
    {"friend", "klaatu"},
    {"battle", "krargh"},
    {"space", "blorpt"},
    {"love", "gruu"},
    {"robot", "jibber"},
    {"earth", "glimmer"},
    {"fire", "frizz"},
    {"water", "squish"},
    {"food", "grumble"},
    {"yes", "yep"},
    {"no", "nah"},
    {"please", "pleez"},
    {"thank you", "thwom"},
    {"goodbye", "namaste"},
    {NULL, NULL} // Sentinel to mark end of dictionary
};

// Function prototypes
char* translateToAlien(const char* input);
void printAlienGreeting();

int main() {
    char input[MAX_INPUT];
    char* alienTranslation;

    printAlienGreeting();

    printf("Enter a phrase in English (or type 'exit' to quit):\n");

    while (1) {
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        if (strcmp(input, "exit") == 0) {
            break; // Exit on 'exit'
        }

        alienTranslation = translateToAlien(input);
        printf("In Alien Language: %s\n", alienTranslation);

        free(alienTranslation); // Free allocated memory
    }

    printf("Translating session ended. See you in the next dimension!\n");
    return 0;
}

void printAlienGreeting() {
    printf("------ Welcome to the Alien Language Translator! ------\n");
    printf("Transform your earthly words into the intergalactic tongue!\n");
    printf("-------------------------------------------------------\n");
}

char* translateToAlien(const char* input) {
    char* result = (char*)malloc(MAX_OUTPUT);
    if (result == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    strcpy(result, input); // Initialize result with the input

    for (int i = 0; alienDictionary[i][0] != NULL; i++) {
        char* pos;
        while ((pos = strstr(result, alienDictionary[i][0])) != NULL) {
            // Replace found word with alien equivalent
            char buffer[MAX_OUTPUT];
            strcpy(buffer, result); // Backup current translation
            buffer[pos - result] = '\0';
            strcat(buffer, alienDictionary[i][1]); // Add alien word
            strcat(buffer, pos + strlen(alienDictionary[i][0])); // Add remainder of string
            strcpy(result, buffer); // Update result
        }
    }
    return result; // Return the translated string
}