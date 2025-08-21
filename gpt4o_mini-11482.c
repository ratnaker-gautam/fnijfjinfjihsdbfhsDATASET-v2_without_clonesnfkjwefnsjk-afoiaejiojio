//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 256  // Maximum size of the input string

// Function to translate English to Cat Language
void translateToCatLanguage(char *input, char *output) {
    int i, j = 0;
    char *vowels = "AEIOUaeiou";
    
    for (i = 0; input[i] != '\0'; i++) {
        // Check if the current character is a vowel
        if (strchr(vowels, input[i]) != NULL) {
            // Replace vowel with 'm'
            output[j++] = 'm';
        } else {
            // Copy the original character
            output[j++] = input[i];
        }
        
        // Add "meow" after every word
        if (input[i] == ' ' || input[i + 1] == '\0') {
            output[j++] = 'm';
            output[j++] = 'e';
            output[j++] = 'o';
            output[j++] = 'w';
            output[j++] = ' ';  // Add space after "meow"
        }
    }
    
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char input[MAX_SIZE];  // Buffer for input sentence
    char output[MAX_SIZE * 2];  // Buffer for translated sentence, large enough to hold the output

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence in English (or type 'exit' to quit): \n");

    while (1) {
        printf("> ");  // Prompt for user input
        fgets(input, sizeof(input), stdin);  // Read a line of input

        // Remove trailing newline character if it exists
        input[strcspn(input, "\n")] = '\0';

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }

        // Translate to Cat Language
        translateToCatLanguage(input, output);
        
        // Print the translated output
        printf("Cat Language: %s\n", output);
    }

    return 0;
}