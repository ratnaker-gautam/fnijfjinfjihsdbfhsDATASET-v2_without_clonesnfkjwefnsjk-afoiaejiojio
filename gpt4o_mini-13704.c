//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 1000
#define MAX_INPUT_LENGTH 1000

// Function prototypes
void load_dictionary(const char *filename, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int *dict_size);
int check_word(const char *word, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int dict_size);
void extract_words(const char *input, char words[MAX_INPUT_LENGTH][MAX_WORD_LENGTH], int *word_count);
void spell_check(const char *input, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int dict_size);

int main() {
    char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dict_size = 0;

    // Load dictionary from a file
    load_dictionary("dictionary.txt", dictionary, &dict_size);

    // Input text to be spell-checked
    char input[MAX_INPUT_LENGTH];
    printf("Enter a text to spell-check:\n");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    // Perform spell check
    spell_check(input, dictionary, dict_size);

    return 0;
}

// Load dictionary words from a file
void load_dictionary(const char *filename, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int *dict_size) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open dictionary file");
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[*dict_size], MAX_WORD_LENGTH, file) && *dict_size < MAX_DICTIONARY_SIZE) {
        dictionary[*dict_size][strcspn(dictionary[*dict_size], "\n")] = 0; // Remove trailing newline
        (*dict_size)++;
    }

    fclose(file);
}

// Check if a word is in the dictionary
int check_word(const char *word, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcasecmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Extract individual words from input string
void extract_words(const char *input, char words[MAX_INPUT_LENGTH][MAX_WORD_LENGTH], int *word_count) {
    char *token;
    char input_copy[MAX_INPUT_LENGTH];
    
    strncpy(input_copy, input, MAX_INPUT_LENGTH);
    token = strtok(input_copy, " ,.!?;:\n");

    while (token != NULL && *word_count < MAX_INPUT_LENGTH) {
        strncpy(words[*word_count], token, MAX_WORD_LENGTH);
        words[*word_count][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null termination
        (*word_count)++;
        token = strtok(NULL, " ,.!?;:\n");
    }
}

// Perform spell check on the input text
void spell_check(const char *input, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int dict_size) {
    char words[MAX_INPUT_LENGTH][MAX_WORD_LENGTH];
    int word_count = 0;

    // Extract words from input
    extract_words(input, words, &word_count);

    printf("Spell Check Results:\n");
    for (int i = 0; i < word_count; i++) {
        if (!check_word(words[i], dictionary, dict_size)) {
            printf("Unknown word: %s\n", words[i]);
        }
    }
}