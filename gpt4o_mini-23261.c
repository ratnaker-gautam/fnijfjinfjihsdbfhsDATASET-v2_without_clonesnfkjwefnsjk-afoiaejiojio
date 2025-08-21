//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 256

// Function prototypes
void translateToAlien(char *input, char *output);
void transformCharacter(char ch, char *result);

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter a phrase in English (Type 'exit' to quit):\n");

    while (1) {
        // Get user input
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);

        // Remove trailing newline from input
        input[strcspn(input, "\n")] = 0;

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Farewell, Earthling!\n");
            break;
        }

        // Translate the input to alien language
        translateToAlien(input, output);
        printf("Translated to Alien Language: %s\n", output);
    }

    return 0;
}

// Function to translate the English input to alien language
void translateToAlien(char *input, char *output) {
    int len = strlen(input);
    int index = 0;

    for (int i = 0; i < len; i++) {
        char transformed[4]; // Assuming transformed character will not exceed 3 chars + null
        transformCharacter(input[i], transformed);
        sprintf(output + index, "%s", transformed);
        index += strlen(transformed);
    }

    output[index] = '\0'; // Null-terminate the output string
}

// Function to transform an individual character to an alien character
void transformCharacter(char ch, char *result) {
    switch (ch) {
        case 'a': strcpy(result, "zq"); break;
        case 'e': strcpy(result, "xv"); break;
        case 'i': strcpy(result, "qw"); break;
        case 'o': strcpy(result, "pl"); break;
        case 'u': strcpy(result, "jr"); break;
        case ' ': strcpy(result, "@"); break; // Space becomes "@"
        case 'A': strcpy(result, "+zq"); break;
        case 'E': strcpy(result, "+xv"); break;
        case 'I': strcpy(result, "+qw"); break;
        case 'O': strcpy(result, "+pl"); break;
        case 'U': strcpy(result, "+jr"); break;
        default: {
            // Default case for all other characters
            sprintf(result, "_%c", ch); // Underscore prefix for other characters
            break;
        }
    }
}