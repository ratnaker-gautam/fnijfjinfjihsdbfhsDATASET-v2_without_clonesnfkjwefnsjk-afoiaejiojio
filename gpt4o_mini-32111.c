//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define MAX_TRANSLATION_SIZE 512

// Function to translate the input phrase to Cat Language
void translate_to_cat_language(const char *input, char *output) {
    int i, j = 0;
    int length = strlen(input);
    
    for (i = 0; i < length; i++) {
        if (isalpha(input[i])) {
            // Convert to lowercase cat sounds "meow", "purr"
            if (input[i] == 'a' || input[i] == 'A') {
                output[j++] = 'm';
                output[j++] = 'e';
                output[j++] = 'o';
                output[j++] = 'w';
            } else if (input[i] == 'e' || input[i] == 'E') {
                output[j++] = 'p';
                output[j++] = 'u';
                output[j++] = 'r';
                output[j++] = 'r';
            } else {
                output[j++] = tolower(input[i]); // Keep it lowercase
            }
        } else {
            output[j++] = input[i]; // Keep non-alphabetic characters unchanged
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char input[MAX_INPUT_SIZE];
    char output[MAX_TRANSLATION_SIZE];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Type a phrase in English and let the magic happen...\n");
    printf("Type 'exit' to quit the program.\n");

    while (1) {
        printf("\nEnter your phrase: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from the input string
        input[strcspn(input, "\n")] = '\0';

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Thanks for using the Cat Language Translator! Goodbye!\n");
            break;
        }
        
        // Translate the input to Cat Language
        translate_to_cat_language(input, output);
        
        // Display the translated phrase
        printf("In Cat Language: %s\n", output);
    }

    return 0;
}