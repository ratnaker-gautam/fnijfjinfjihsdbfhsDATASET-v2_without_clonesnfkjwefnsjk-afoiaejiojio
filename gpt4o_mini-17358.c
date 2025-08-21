//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 30
#define DELIMITER " "  // Delimiter for splitting words

void translate_to_cat_language(char *input, char *output) {
    char *token;
    char translated_word[MAX_WORD_LENGTH];

    // Use strtok to split the input into words
    token = strtok(input, DELIMITER);
    while (token != NULL) {
        // Create "cat" version of the word by appending "meow"
        snprintf(translated_word, sizeof(translated_word), "%s meow", token);
        // Append translated word to output
        if (output[0] != '\0') {
            strcat(output, " ");  // Add a space if output is not empty
        }
        strcat(output, translated_word);
        
        // Get the next word
        token = strtok(NULL, DELIMITER);
    }
}

int main() {
    // Grateful greeting
    printf("Welcome to the Cat Language Translator!\n");
    printf("Let’s turn your sentences into purr-fect Cat Language!\n");

    char input[256];  // Buffer for user input
    char output[1024] = "";  // Buffer for output translation

    // Get user input
    printf("Please enter a sentence (max 255 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input if present
    input[strcspn(input, "\n")] = 0;

    // Run translation function
    translate_to_cat_language(input, output);

    // Show the translated Cat Language
    printf("In Cat Language, that would be: %s\n", output);
    
    // Thank the user for their interaction
    printf("Thank you for using the Cat Language Translator! Have a meow-velous day!\n");

    return 0;
}