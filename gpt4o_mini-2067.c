//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_TRANSLATIONS 100

// Function prototypes
void toCatLanguage(const char *input, char *output);
void printWelcomeMessage();
void getUserInput(char *input);
void translateAndDisplay(const char *input);

// Main function
int main() {
    char input[MAX_WORD_LENGTH];
    char output[MAX_WORD_LENGTH * 2]; // Output can be larger

    printWelcomeMessage();

    while (1) {
        getUserInput(input);
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Cat Language Translator. Meow!\n");
            break;
        }
        translateAndDisplay(input);
    }

    return 0;
}

// Function to display a welcome message
void printWelcomeMessage() {
    printf("Welcome to the Cat Language Translator!\n");
    printf("Type 'exit' to quit anytime.\n");
    printf("Please input your English words to translate into Cat Language:\n");
}

// Function to get user input with trim and safety checks
void getUserInput(char *input) {
    printf("> ");
    if (fgets(input, MAX_WORD_LENGTH, stdin) != NULL) {
        input[strcspn(input, "\n")] = 0; // Remove the newline character
    } else {
        fprintf(stderr, "Error reading input. Try again.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to translate English to Cat Language
void toCatLanguage(const char *input, char *output) {
    const char *catSuffixes[] = {"meow", "purr", "hiss", "mew", "feline"};
    char *token;
    char tempOutput[MAX_WORD_LENGTH * 2] = "";

    token = strtok((char *)input, " ");  // Tokenize input sentences
    while (token != NULL) {
        // Append the original word with "purr" for translation
        snprintf(tempOutput + strlen(tempOutput), sizeof(tempOutput) - strlen(tempOutput), "%s-%s ", token, catSuffixes[rand() % 5]);
        token = strtok(NULL, " ");
    }

    snprintf(output, MAX_WORD_LENGTH * 2, "%s", tempOutput);
}

// Function to translate and display the result
void translateAndDisplay(const char *input) {
    char output[MAX_WORD_LENGTH * 2]; // Output can be larger
    toCatLanguage(input, output);
    printf("Cat Language Translation: %s\n", output);
}