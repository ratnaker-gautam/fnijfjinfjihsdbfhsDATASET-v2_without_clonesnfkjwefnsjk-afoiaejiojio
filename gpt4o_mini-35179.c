//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT 256
#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20

const char *catWords[10][2] = {
    {"hello", "meow"},
    {"friend", "paw-some"},
    {"food", "purr-ple delight"},
    {"play", "furry fun"},
    {"sleep", "nap-time"},
    {"love", "purr-fect affection"},
    {"happy", "feline joy"},
    {"home", "cat palace"},
    {"toy", "claw-some object"},
    {"bye", "purrs and wagging tails"},
};

// Function to translate a single word
const char* translateWord(const char* word) {
    for (int i = 0; i < 10; i++) {
        if (strcasecmp(word, catWords[i][0]) == 0) {
            return catWords[i][1];
        }
    }
    // If the word is not in the list, return original word
    return word;
}

// Function to split input string into words and translate
void translateSentence(const char *input, char *output) {
    char *word;
    char buffer[MAX_INPUT];
    strcpy(buffer, input);
    
    // Initialize output
    output[0] = '\0';

    // Split by spaces
    word = strtok(buffer, " ");
    
    while (word != NULL) {
        // Translate the word and append to output
        strcat(output, translateWord(word));
        strcat(output, " ");
        word = strtok(NULL, " ");
    }
}

// Function to convert sentence into Cat Language
void catLanguageTranslator() {
    char input[MAX_INPUT];
    char output[MAX_INPUT * 2]; // Output buffer to hold the translated sentence

    printf("Welcome to the Cat Language Translator!\n");
    printf("Type a sentence in English and watch the magic happen!\n");
    printf("Type 'exit' to end the program.\n");

    // Loop until user exits
    while (1) {
        printf("\nEnter your sentence: ");
        fgets(input, MAX_INPUT, stdin);
        
        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcasecmp(input, "exit") == 0) {
            printf("Exiting... Thank you for using the Cat Language Translator! Meow!\n");
            break;
        }

        // Translate input sentence to Cat Language
        translateSentence(input, output);
        printf("In Cat Language: %s\n", output);
    }
}

int main() {
    catLanguageTranslator();
    return 0;
}