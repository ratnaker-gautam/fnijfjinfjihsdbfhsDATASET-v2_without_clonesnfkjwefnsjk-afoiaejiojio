//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of the input and translation
#define MAX_INPUT 1024
#define MAX_OUTPUT 2048

// Define the structure for the language mapper
typedef struct {
    char *english;
    char *alien;
} LanguageMapper;

// Function Declarations
void initializeDictionary(LanguageMapper *dictionary);
void translateToAlien(char *input, char *output, LanguageMapper *dictionary, int dictSize);
void printWelcomeMessage();

int main() {
    char input[MAX_INPUT];
    char output[MAX_OUTPUT];
    
    // Alien Language Dictionary
    LanguageMapper dictionary[10];
    int dictSize = 0;

    // Initializing the alien dictionary
    initializeDictionary(dictionary);
    dictSize = 10; // Number of elements added to the dictionary

    // Print welcome message
    printWelcomeMessage();

    while (1) {
        printf("\nEnter text to translate to the Alien Language (or 'exit' to quit): ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character
        
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Translate the input to Alien Language
        translateToAlien(input, output, dictionary, dictSize);
        
        // Show the translated output
        printf("Translated to Alien Language: %s\n", output);
    }

    return 0;
}

void initializeDictionary(LanguageMapper *dictionary) {
    // Populate the dictionary with English to Alien translations
    dictionary[0].english = "hello";
    dictionary[0].alien = "zkvl";
    
    dictionary[1].english = "world";
    dictionary[1].alien = "gqrom";

    dictionary[2].english = "cyber";
    dictionary[2].alien = "jysn";

    dictionary[3].english = "punk";
    dictionary[3].alien = "kybor";

    dictionary[4].english = "language";
    dictionary[4].alien = "qorrsh";

    dictionary[5].english = "translate";
    dictionary[5].alien = "vletrun";

    dictionary[6].english = "code";
    dictionary[6].alien = "xai";

    dictionary[7].english = "light";
    dictionary[7].alien = "lira";

    dictionary[8].english = "dark";
    dictionary[8].alien = "knar";

    dictionary[9].english = "future";
    dictionary[9].alien = "tyrik";
}

void translateToAlien(char *input, char *output, LanguageMapper *dictionary, int dictSize) {
    // Clear output buffer
    output[0] = '\0';
    
    char *token = strtok(input, " ");
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < dictSize; i++) {
            if (strcasecmp(token, dictionary[i].english) == 0) {
                strcat(output, dictionary[i].alien);
                strcat(output, " "); // Add space after each translated word
                found = 1;
                break;
            }
        }
        if (!found) {
            // If no translation found, add the original token
            strcat(output, token);
            strcat(output, " ");
        }
        token = strtok(NULL, " ");
    }
    
    // Trim the last space
    if (strlen(output) > 0) {
        output[strlen(output) - 1] = '\0';
    }
}

void printWelcomeMessage() {
    printf("=====================================\n");
    printf("   Welcome to the Cyberpunk \n");
    printf("   Alien Language Translator!\n");
    printf("  Type your message below for a\n");
    printf("    translation into anotherworld!\n");
    printf("=====================================\n");
}