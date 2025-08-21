//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Function to convert a character to Cat Language
void toCatLanguage(const char *input, char *output) {
    int i, j = 0;
    int len = strlen(input);
    
    for (i = 0; i < len; ++i) {
        char c = input[i];
        if (isalpha(c)) { // Check if the character is alphabet
            if (strchr("AEIOUaeiou", c)) {
                // For vowels, append "meow"
                strcpy(&output[j], "meow");
                j += 4; // Move the index forward by 4 characters
            } else {
                // For consonants, just copy the character
                output[j++] = c;
            }
        } else if (isspace(c)) {
            // For space, append "purr"
            strcpy(&output[j], "purr");
            j += 4; // Move the index forward by 4 characters
        }
    }
    // End the translation with 'mew!'
    strcpy(&output[j], "mew!\0");
}

// Main function to execute the translator
int main() {
    char input[256];    // Buffer for user input
    char output[512];   // Buffer for translated output
    
    printf("Welcome to the C Cat Language Translator!\n");
    printf("Please enter a sentence in English:\n");
    
    // Read the input sentence from the user
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character
        size_t length = strlen(input);
        if (length > 0 && input[length - 1] == '\n') {
            input[length - 1] = '\0';
        }
        
        // Convert the input to Cat Language
        toCatLanguage(input, output);
        
        // Display the Cat Language result
        printf("In Cat Language, that is:\n");
        printf("%s\n", output);
    } else {
        printf("Error reading input!\n");
    }
    
    return 0;
}