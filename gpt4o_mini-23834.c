//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT 100
#define MAX_OUTPUT 200

void toAlienLanguage(char* input, char* output) {
    // Basic translations
    const char* englishWords[] = {"hello", "friend", "happy", "space", "cat", "dog", "star", "light", "alien", "world"};
    const char* alienWords[] = {"xelo", "frlond", "hapi", "spz", "kat", "dorg", "stara", "liten", "alaz", "vorld"};
    
    char* token = strtok(input, " ");
    int index;
    output[0] = '\0'; // Clear the output string

    while (token != NULL) {
        // Convert token to lowercase
        for (int i = 0; token[i]; i++) {
            token[i] = tolower(token[i]);
        }
        
        // Find the translation
        index = -1;
        for (int i = 0; i < sizeof(englishWords) / sizeof(englishWords[0]); i++) {
            if (strcmp(token, englishWords[i]) == 0) {
                index = i;
                break;
            }
        }
        
        // Concatenate the output
        if (index != -1) {
            strcat(output, alienWords[index]);
        } else {
            strcat(output, token); // untranslated words remain the same
        }
        strcat(output, " "); // add a space after each word
        token = strtok(NULL, " ");
    }
}

int main() {
    char input[MAX_INPUT];
    char output[MAX_OUTPUT];

    printf("👽 Welcome to the Alien Language Translator! 👽\n");
    printf("Type a phrase in English, and I'll translate it into my alien language! 🌠\n");
    printf("You can type up to 100 characters. Type 'exit' to leave. 🛸\n");

    while (1) {
        printf("\nEnter your phrase: ");
        fgets(input, MAX_INPUT, stdin);
        
        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("👋 Farewell, Earthling! Until we meet again in the cosmos! 🌌\n");
            break;
        }

        // Translate to alien language
        toAlienLanguage(input, output);

        // Displaying the results
        printf("✨ Your phrase in Alien Language: %s✨\n", output);
    }

    return 0;
}