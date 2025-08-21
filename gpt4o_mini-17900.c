//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define maximum lengths for input and output
#define MAX_INPUT_LENGTH 1024
#define MAX_TRANSLATED_LENGTH 2048

// This function will seek into the Cat language dictionary
void translate_to_cat(const char *input, char *output) {
    // Use a simple dictionary for the translation
    if (strcmp(input, "Hello") == 0) {
        strcpy(output, "Meow");
    } else if (strcmp(input, "Goodbye") == 0) {
        strcpy(output, "Purr");
    } else if (strcmp(input, "Please") == 0) {
        strcpy(output, "Paw-lease");
    } else if (strcmp(input, "Thank you") == 0) {
        strcpy(output, "Meow-thank you");
    } else if (strcmp(input, "Yes") == 0) {
        strcpy(output, "Mew");
    } else if (strcmp(input, "No") == 0) {
        strcpy(output, "Nyaa");
    } else {
        // Fallback for unrecognized phrases
        snprintf(output, MAX_TRANSLATED_LENGTH, "Translation not found for: %s", input);
    }
}

// Main function to handle user input and execute translation
int main() {
    char input[MAX_INPUT_LENGTH];
    char translated[MAX_TRANSLATED_LENGTH];
    
    printf("Welcome to the Cat Language Translator!\n");
    printf("Type a phrase in English and see it translated to Cat language.\n");
    printf("Type 'exit' to quit the program.\n\n");
    
    while (1) {
        printf("Enter a phrase: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;
        
        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Cat Translator. Meow!\n");
            break;
        }

        // Perform the translation
        translate_to_cat(input, translated);
        
        // Display the result
        printf("In Cat language: %s\n\n", translated);
    }

    return 0;
}