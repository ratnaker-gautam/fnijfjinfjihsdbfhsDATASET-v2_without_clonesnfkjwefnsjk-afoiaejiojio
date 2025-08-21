//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 256
#define MAX_WORDS 50
#define CAT_SOUND "Meow"

void translate_to_cat_language(const char *input, char *output) {
    char word[MAX_INPUT_LENGTH];
    char *token;
    int is_first_word = 1;
    
    // Split input into words
    token = strtok(strdup(input), " ");
    while (token != NULL) {
        // Prepare the translation of the word
        if (!is_first_word) {
            strcat(output, " "); // Add a space if not the first word
        } else {
            is_first_word = 0;
        }

        // Translate each word to Cat Language
        if (strcmp(token, "hello") == 0) {
            strcat(output, "Meow-holla");
        } else if (strcmp(token, "friend") == 0) {
            strcat(output, "furry buddy");
        } else if (strcmp(token, "cute") == 0) {
            strcat(output, "paw-some");
        } else if (strcmp(token, "hello") == 0) {
            strcat(output, "Meow-holla");
        } else if (strcmp(token, "goodbye") == 0) {
            strcat(output, "Paw-tata");
        } else if (strcmp(token, "yes") == 0) {
            strcat(output, "Meow-yes");
        } else if (strcmp(token, "no") == 0) {
            strcat(output, "Meow-no");
        } else {
            // Default translation
            strcat(output, token);
            strcat(output, "-Meow");
        }
        
        token = strtok(NULL, " ");
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_INPUT_LENGTH * 2];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Type a sentence in English (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0; 
        
        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Goodbye! May your purrs be plenty.\n");
            break;
        }

        // Reset output
        output[0] = '\0';

        // Translate the input to Cat Language
        translate_to_cat_language(input, output);

        // Output the result
        printf("In Cat Language: %s\n", output);
    }

    return 0;
}