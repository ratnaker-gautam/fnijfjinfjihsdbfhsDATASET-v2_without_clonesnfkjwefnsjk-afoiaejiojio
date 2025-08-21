//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICT_WORDS 1000
#define MAX_TEXT_LENGTH 10000

// Function declarations
bool load_dictionary(const char *filename, char dictionary[MAX_DICT_WORDS][MAX_WORD_LENGTH], int *word_count);
bool is_word_in_dictionary(const char *word, char dictionary[MAX_DICT_WORDS][MAX_WORD_LENGTH], int word_count);
void spell_check(const char *text, char dictionary[MAX_DICT_WORDS][MAX_WORD_LENGTH], int word_count);

int main() {
    char dictionary[MAX_DICT_WORDS][MAX_WORD_LENGTH];
    int word_count = 0;

    if (!load_dictionary("dictionary.txt", dictionary, &word_count)) {
        fprintf(stderr, "Error loading dictionary file.\n");
        return EXIT_FAILURE;
    }

    char text[MAX_TEXT_LENGTH];
    printf("Enter the text to spell check (Press Ctrl+D to end input):\n");
    
    // Read input text
    if (fgets(text, sizeof(text), stdin) == NULL) {
        fprintf(stderr, "Error reading input text.\n");
        return EXIT_FAILURE;
    }
    
    spell_check(text, dictionary, word_count);
    return EXIT_SUCCESS;
}

bool load_dictionary(const char *filename, char dictionary[MAX_DICT_WORDS][MAX_WORD_LENGTH], int *word_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return false; // Couldn't open the file
    }

    char word[MAX_WORD_LENGTH];
    while (fgets(word, sizeof(word), file) != NULL) {
        word[strcspn(word, "\n")] = '\0'; // Remove the newline character
        strcpy(dictionary[*word_count], word);
        (*word_count)++;
    }

    fclose(file);
    return true;
}

bool is_word_in_dictionary(const char *word, char dictionary[MAX_DICT_WORDS][MAX_WORD_LENGTH], int word_count) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return true; // Word found in the dictionary
        }
    }
    return false; // Word not found
}

void spell_check(const char *text, char dictionary[MAX_DICT_WORDS][MAX_WORD_LENGTH], int word_count) {
    char *token;
    char *text_copy = strdup(text);
    
    token = strtok(text_copy, " .,!?;:\"()[]{}-");
    while (token != NULL) {
        if (!is_word_in_dictionary(token, dictionary, word_count)) {
            printf("Misspelled word: %s\n", token);
        }
        token = strtok(NULL, " .,!?;:\"()[]{}-");
    }

    free(text_copy);
}