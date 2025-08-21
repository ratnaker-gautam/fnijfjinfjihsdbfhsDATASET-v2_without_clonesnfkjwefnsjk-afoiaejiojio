//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define CAT_WORD_COUNT 7
#define ENGLISH_WORD_LEN 20
#define CAT_WORD_LEN 10

// Define a basic translation dictionary
const char *englishToCat[CAT_WORD_COUNT][2] = {
    {"hello", "meow"},
    {"friend", "purr"},
    {"hungry", "mew"},
    {"play", "chase"},
    {"water", "splash"},
    {"sleep", "naptime"},
    {"cat", "felis"}
};

// Function to translate an English word to Cat language
const char* translateToCat(const char *word) {
    for (int i = 0; i < CAT_WORD_COUNT; i++) {
        if (strcmp(word, englishToCat[i][0]) == 0) {
            return englishToCat[i][1];
        }
    }
    return word; // Return the original word if no translation found
}

// Function to translate an entire sentence
void translateSentence(const char *input, char *output) {
    char *token;
    char delim[] = " ";
    char sentence[MAX_INPUT_SIZE];
    strcpy(sentence, input);

    // Start with an empty output
    output[0] = '\0';

    // Tokenize the input sentence
    token = strtok(sentence, delim);
    while (token != NULL) {
        // Translate the current word and concatenate to output
        const char *catWord = translateToCat(token);
        strcat(output, catWord);
        strcat(output, " "); // Add space between words
        token = strtok(NULL, delim);
    }
    // Remove the trailing space
    if (strlen(output) > 0) {
        output[strlen(output) - 1] = '\0';
    }
}

// Function to display the translation menu
void displayMenu() {
    printf("------------------------------------------------\n");
    printf("       Welcome to the Cat Language Translator      \n");
    printf("------------------------------------------------\n");
    printf("Instructions: Type a sentence in English and press enter.\n");
    printf("To exit, type 'quit' or 'exit'.\n");
    printf("------------------------------------------------\n");
}

// Main function
int main() {
    char input[MAX_INPUT_SIZE];
    char output[MAX_INPUT_SIZE * 2]; // Allocate more space for the translated sentence

    displayMenu();

    while (1) {
        printf("Enter a sentence: ");
        fgets(input, MAX_INPUT_SIZE, stdin);
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        // Check for exit conditions
        if (strcasecmp(input, "quit") == 0 || strcasecmp(input, "exit") == 0) {
            printf("Exiting the Cat Language Translator. Have a purr-fect day!\n");
            break;
        }

        // Translate the input sentence to Cat language
        translateSentence(input, output);
        printf("Translated to Cat language: %s\n", output);
    }

    return 0;
}