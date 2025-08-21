//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_SIZE 256
#define MAX_WORDS 50

// Function declarations
void translateToCatLanguage(char *input);
char* translateWord(char *word);

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Welcome to the Cat Language Translator! 🐱\n");
    printf("We are grateful for your interest in exploring the wonders of cat communication!\n");
    printf("Please enter a phrase in English (or type 'exit' to quit): ");

    while (fgets(input, sizeof(input), stdin)) {
        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Cat Language Translator! Have a purr-fect day! 🐾\n");
            break;
        }

        printf("Translating to Cat Language...\n");
        translateToCatLanguage(input);
        printf("\nPlease enter another phrase (or type 'exit' to quit): ");
    }

    return 0;
}

// Function to translate a whole input phrase
void translateToCatLanguage(char *input) {
    char *word;
    char *words[MAX_WORDS];
    int wordCount = 0;

    // Tokenize the input string into words
    word = strtok(input, " ");
    while (word != NULL) {
        if (wordCount < MAX_WORDS) {
            words[wordCount++] = word;
        }
        word = strtok(NULL, " ");
    }

    // Translate each word to Cat Language
    for (int i = 0; i < wordCount; i++) {
        printf("%s ", translateWord(words[i]));
    }
    printf("\n");
}

// Function to translate a single word into Cat Language
char* translateWord(char *word) {
    // Allocating memory for the translated word
    int newLength = strlen(word) + 3; // adding "meow" and a null terminator
    char *catWord = (char *) malloc(newLength);

    // Gratitude for the creativity in words
    sprintf(catWord, "%s-meow", word);
    return catWord; // Return the new "cat" word
}