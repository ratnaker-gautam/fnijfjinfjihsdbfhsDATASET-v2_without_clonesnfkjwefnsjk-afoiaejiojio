//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Structure to hold Cat words and their translations
typedef struct {
    char *catWord;
    char *englishTranslation;
} CatDictionary;

// A simple dictionary of Cat words
CatDictionary dictionary[] = {
    {"meow", "hello"},
    {"purr", "I love you"},
    {"hiss", "go away"},
    {"mew", "please"},
    {"nya", "yes"},
    {"nyaa", "no"},
    {"paw", "friend"},
    {"tail", "family"},
    {"scratch", "help"},
    {"whiskers", "happy"}
};

#define DICTIONARY_SIZE (sizeof(dictionary) / sizeof(dictionary[0]))

// Function to translate Cat language to English
const char* translateCatWord(const char *catWord) {
    for (size_t i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcasecmp(catWord, dictionary[i].catWord) == 0) {
            return dictionary[i].englishTranslation;
        }
    }
    return "unknown";  // If the word is not in the dictionary
}

// Function to tokenize the input string
void tokenizeInput(char *input, char **tokens, int *tokenCount) {
    char *token = strtok(input, " ");
    while (token != NULL) {
        tokens[(*tokenCount)++] = token;
        token = strtok(NULL, " ");
    }
}

// Function to translate a full sentence
void translateSentence(const char *input) {
    char *tokens[MAX_LENGTH];
    int tokenCount = 0;

    // Create a mutable copy of the input to tokenize it
    char *mutableInput = strdup(input);
    if (mutableInput == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        return;
    }

    tokenizeInput(mutableInput, tokens, &tokenCount);

    printf("Cat Language: \"%s\"\n", input);
    printf("Translation: ");
    for (int i = 0; i < tokenCount; i++) {
        const char *translatedWord = translateCatWord(tokens[i]);
        printf("%s ", translatedWord);
    }
    printf("\n");

    free(mutableInput);
}

// Function to read input from the user
void readInput() {
    char input[MAX_LENGTH];

    printf("Enter a sentence in Cat Language (type 'exit' to quit): ");
    while (fgets(input, sizeof(input), stdin)) {
        // Remove the newline character
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            break;
        }

        translateSentence(input);
        printf("\nEnter a sentence in Cat Language (type 'exit' to quit): ");
    }
}

int main() {
    printf("Welcome to the Cat Language Translator!\n");
    readInput();
    printf("Thank you for using the translator! Goodbye!\n");
    return 0;
}