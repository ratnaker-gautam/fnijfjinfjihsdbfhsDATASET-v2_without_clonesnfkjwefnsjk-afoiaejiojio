//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define MAX_OUTPUT_LENGTH (MAX_INPUT_LENGTH * 2)

const char *cat_dictionary[26] = {
    "meow", "paw", "purr", "hiss", "mew", "whisker", "scratch", 
    "tail", "play", "nap", "fish", "yarn", "sun", "paw-some", 
    "scratch", "cuddle", "pounce", "mice", "treat", "snuggle", 
    "lick", "zoom", "fetch", "kitten", "paws", "fur"
};

// Function to convert English to Cat Language
void translate_to_cat_language(char *input, char *output) {
    char *word;
    output[0] = '\0'; // Initialize output as an empty string

    word = strtok(input, " ");
    while (word != NULL) {
        for (int i = 0; i < strlen(word); ++i) {
            char c = tolower(word[i]);
            if (c >= 'a' && c <= 'z') {
                strcat(output, cat_dictionary[c - 'a']); // Append corresponding cat word
                strcat(output, " "); // Add a space after each word
                break; // Only translate the first letter of each word
            }
        }
        word = strtok(NULL, " ");
    }

    // Remove the trailing space from output
    if (strlen(output) > 0) {
        output[strlen(output) - 1] = '\0';
    }
}

// Function to add tail-wagging to the output
void add_tail_wagging(char *output) {
    char tail_wagging[MAX_OUTPUT_LENGTH];
    snprintf(tail_wagging, sizeof(tail_wagging), "%s... wag wag! ^^", output);
    strcpy(output, tail_wagging);
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_OUTPUT_LENGTH];

    printf("Welcome to the Cat Language Translator! =^.^=\n");
    printf("Please enter a sentence (max %d characters): ", MAX_INPUT_LENGTH);
    
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character from input, if present
        input[strcspn(input, "\n")] = 0;
        
        // Translate the input to Cat Language
        translate_to_cat_language(input, output);

        // Add tail-wagging effect
        add_tail_wagging(output);

        // Output the result
        printf("In Cat Language: %s\n", output);
    } else {
        printf("Input error! Please try again.\n");
    }

    return 0;
}