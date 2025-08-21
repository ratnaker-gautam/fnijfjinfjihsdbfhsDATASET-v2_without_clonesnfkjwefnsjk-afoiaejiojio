//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256
#define ALIEN_WORDS 10

// Function prototypes
void translateToAlien(char *input, char *output);
void printHelp();

// Predefined Alien vocabulary
const char *englishWords[ALIEN_WORDS] = {
    "hello", "world", "alien", "language", "translate", 
    "computer", "friend", "open", "close", "code"
};

const char *alienWords[ALIEN_WORDS] = {
    "zyxap", "qwert", "xnpq", "azsdfg", "tranzal",
    "plqntar", "fytry", "jklmn", "opqrs", "dmtz"
};

// Main function
int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printHelp();

    while (1) {
        printf("\nEnter an English phrase to translate (or type 'exit' to quit): ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove trailing newline from input
        input[strcspn(input, "\n")] = 0;
        
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        }

        translateToAlien(input, output);
        printf("Translated to Alien language: %s\n", output);
    }

    return 0;
}

// Function to translate English to Alien language
void translateToAlien(char *input, char *output) {
    char *token;
    char tempOutput[MAX_LENGTH] = "";
    
    // Split input into words and translate them
    token = strtok(input, " ");
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < ALIEN_WORDS; i++) {
            if (strcasecmp(token, englishWords[i]) == 0) {
                strcat(tempOutput, alienWords[i]);
                strcat(tempOutput, " ");
                found = 1;
                break;
            }
        }

        // If word is not found, keep it as is
        if (!found) {
            strcat(tempOutput, token);
            strcat(tempOutput, " ");
        }

        token = strtok(NULL, " ");
    }

    // Remove trailing space
    tempOutput[strcspn(tempOutput, " ")] = 0; 
    strcpy(output, tempOutput);
}

// Function to print help instructions
void printHelp() {
    printf("Instructions:\n");
    printf("1. Type your English phrase.\n");
    printf("2. Type 'exit' to quit the program.\n");
    printf("3. Supported words: hello, world, alien, language, translate, computer, friend, open, close, code.\n");
    printf("4. Words not found in the vocabulary will remain unchanged in the output.\n");
}