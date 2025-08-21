//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 255
#define MAX_OUTPUT_LENGTH 1024

// Function to translate the English words to Cat Language
void translateToCatLanguage(const char *input, char *output) {
    // Initialize output
    output[0] = '\0';

    // Temporary buffer for each word
    char word[MAX_INPUT_LENGTH];
    int word_index = 0;

    // Tokenization of input string by spaces
    for (int i = 0; ; i++) {
        if (input[i] == ' ' || input[i] == '\0') {
            word[word_index] = '\0'; // End current word

            // 'Translate' the word in a fun way
            if (strcmp(word, "hello") == 0) {
                strcat(output, "meow! ");
            } else if (strcmp(word, "cat") == 0) {
                strcat(output, "purr! ");
            } else if (strcmp(word, "food") == 0) {
                strcat(output, "nomnom! ");
            } else if (strcmp(word, "happy") == 0) {
                strcat(output, "purrpurr! ");
            } else if (strcmp(word, "play") == 0) {
                strcat(output, "chase! ");
            } else if (strcmp(word, "sleep") == 0) {
                strcat(output, "zzz... ");
            } else if (strcmp(word, "love") == 0) {
                strcat(output, "paw! ");
            } else {
                // For words not in the dictionary, say meow
                strcat(output, "meow ");
            }

            // Reset word index
            word_index = 0;

            // End loop if we hit the end of input
            if (input[i] == '\0') break;
        } else {
            word[word_index++] = input[i];
        }
    }
}

// Main function to execute the translation
int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_OUTPUT_LENGTH];
    
    printf("Welcome to the Cat Language Translator! 🐾\n");
    printf("Enter a sentence in English (max 255 characters): ");
    
    // Read input from user
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }

    // Remove newline character at the end, if any
    input[strcspn(input, "\n")] = 0;

    // Translate the input to Cat Language
    translateToCatLanguage(input, output);

    // Print the translated output
    printf("Translated to Cat Language: %s\n", output);
    
    // Surprise element! Let's meow it out!
    printf("Meowy surprise! Your cat would say: %s\n", output);

    return 0;
}