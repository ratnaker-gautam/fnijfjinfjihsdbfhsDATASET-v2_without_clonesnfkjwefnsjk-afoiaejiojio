//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_BUFFER 1024
#define DELIMITER " "

void to_cat_language(char *input, char *output) {
    // Define replacement pairs from English to Cat language
    const char *english_words[] = {
        "hello", "world", "cat", 
        "dog", "love", "play", 
        "food", "sleep", "fun"
    };

    const char *cat_words[] = {
        "meow", "purr", "feline",
        "woof", "paws", "chase",
        "whiskers", "nap", "paw-ty"
    };

    char *token = strtok(input, DELIMITER);
    output[0] = '\0'; // Initialize output string

    while(token != NULL) {
        int found = 0;
        for(int i = 0; i < sizeof(english_words) / sizeof(english_words[0]); i++) {
            if(strcmp(token, english_words[i]) == 0) {
                strcat(output, cat_words[i]);
                found = 1;
                break;
            }
        }
        
        // If no match is found, keep the original word
        if (!found) {
            strcat(output, token);
        }
        strcat(output, " "); // Add space after each word
        token = strtok(NULL, DELIMITER);
    }
}

int main() {
    char input[MAX_BUFFER];
    char output[MAX_BUFFER];

    printf("Welcome to the Cat Language Translator! 🐱\n");
    printf("Enter a sentence in English (Type 'exit' to quit):\n");

    while(1) {
        printf("> ");
        if(fgets(input, sizeof(input), stdin) == NULL) {
            break; // Handling unexpected input
        }

        // Remove newline character
        input[strcspn(input, "\n")] = '\0'; 

        if (strcmp(input, "exit") == 0) {
            break; // Exit command
        }

        to_cat_language(input, output);
        printf("Translated to Cat Language: %s\n", output);
    }

    printf("Goodbye! Enjoy your cat conversations!\n");
    return 0;
}