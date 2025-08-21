//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICT_SIZE 1000

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a word exists in the dictionary
int check_word_in_dict(const char *word, const char *dictionary[], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to display suggestions (this is a basic version)
void suggest_word(const char *wrong_word) {
    printf("Did you mean:\n");
    char suggestion[MAX_WORD_LENGTH];
    for (int i = 0; i < strlen(wrong_word); i++) {
        for (int j = 'a'; j <= 'z'; j++) {
            if (j != wrong_word[i]) {
                strncpy(suggestion, wrong_word, i);
                suggestion[i] = j;
                suggestion[i + 1] = '\0';
                printf("  - %s\n", suggestion);
            }
        }
    }
}

int main() {
    // Sample dictionary of words
    const char *dictionary[DICT_SIZE] = {
        "the", "quick", "brown", "fox", "jumps",
        "over", "lazy", "dog", "hello", "world",
        "example", "spell", "checker", "correct", "suggest",
        "running", "code", "cat", "dog", "fish"
    };
    int dict_size = 20;

    // Header
    printf("Welcome to the Enchanted Spell Checker!\n");
    printf("Please enter a sentence to check:\n");

    // Read user input
    char input[1000];
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    // Tokenize input into words
    char *token = strtok(input, " ");
    while (token != NULL) {
        // Convert token to lowercase for comparison
        char word[MAX_WORD_LENGTH];
        strcpy(word, token);
        to_lowercase(word);

        // Check if the word is in the dictionary
        if (!check_word_in_dict(word, dictionary, dict_size)) {
            printf("Misspelled word: %s\n", word);
            suggest_word(word);
        }

        token = strtok(NULL, " ");
    }

    printf("Spell checking completed.\n");
    return 0;
}