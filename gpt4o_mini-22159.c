//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define MAX_OUTPUT_LENGTH 512

// Function to transform English to Cat Language
void translateToCatLanguage(const char *input, char *output) {
    int i, j = 0;
    output[0] = '\0'; // Initialize output string

    for (i = 0; input[i] != '\0'; i++) {
        // Convert letters to lowercase for processing
        char current = tolower(input[i]);
        
        // Modify vowels to mimic cat sounds
        if (strchr("aeiou", current)) {
            // Append a playful sound
            strcat(output, "meow");
            j += 4; // Move index forward by 4 for "meow"
        } else if (isalpha(current)) {
            // Otherwise, we just append the consonant itself and "purr"
            output[j++] = current;
            strcat(output, "purr");
            j += 4; // Move index forward by 4 for "purr"
        } else {
            // Just append any non-alphabetical characters as is
            output[j++] = current;
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_OUTPUT_LENGTH];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Please enter a sentence to translate into Cat Language:\n");
    
    // Read user input
    if (fgets(input, MAX_INPUT_LENGTH, stdin) != NULL) {
        // Remove newline character, if there
        input[strcspn(input, "\n")] = '\0';
        
        // Translate input to Cat Language
        translateToCatLanguage(input, output);
        
        // Print the translated output
        printf("Translation in Cat Language:\n%s\n", output);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}