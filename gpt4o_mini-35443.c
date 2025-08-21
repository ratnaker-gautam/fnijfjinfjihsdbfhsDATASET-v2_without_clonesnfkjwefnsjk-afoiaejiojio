//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 50

// Cat Language rules
char *cat_word(char *word) {
    size_t len = strlen(word);
    char *cat_word = (char *)malloc((len + 5) * sizeof(char)); // Allocate memory for cat word
    if (!cat_word) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    // Cat Language transformation rule
    snprintf(cat_word, len + 5, "%s-meow", word); // Append "-meow" to the word
    return cat_word;
}

// Function to tokenize input
int tokenize_input(char *input, char **tokens) {
    int token_count = 0;
    char *token = strtok(input, " ");
    while (token != NULL && token_count < MAX_WORDS) {
        tokens[token_count++] = token;
        token = strtok(NULL, " ");
    }
    return token_count;
}

// Main translation function
void translate_to_cat_language(char *input) {
    char *tokens[MAX_WORDS];
    int word_count = tokenize_input(input, tokens);
    
    printf("Translating to Cat Language:\n");
    for (int i = 0; i < word_count; i++) {
        char *catTranslation = cat_word(tokens[i]);
        printf("English: %s => Cat Language: %s\n", tokens[i], catTranslation);
        free(catTranslation); // Free allocated memory
    }
}

int main() {
    char input[500];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence to translate (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            break;
        }

        translate_to_cat_language(input);
    }

    printf("Thanks for using the Cat Language Translator! Goodbye!\n");
    return 0;
}