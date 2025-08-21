//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 10000
#define MAX_TEXT_SIZE 5000

// Function prototypes
void load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *dict_size);
void check_spelling(const char *text, char dictionary[][MAX_WORD_LENGTH], int dict_size);
int is_word_in_dictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_size);
void to_lowercase(char *str);

int main() {
    char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dict_size = 0;
    char text[MAX_TEXT_SIZE];

    // Load the dictionary from a file
    load_dictionary("dictionary.txt", dictionary, &dict_size);

    // Read the text to check
    printf("Enter text to check (end with 'END'):\n");
    while (fgets(text, MAX_TEXT_SIZE, stdin)) {
        if (strcmp(text, "END\n") == 0) {
            break;
        }
        // Check the spelling of the input text
        check_spelling(text, dictionary, dict_size);
    }

    return 0;
}

void load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *dict_size) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[*dict_size], MAX_WORD_LENGTH, file)) {
        // Remove newline character
        dictionary[*dict_size][strcspn(dictionary[*dict_size], "\n")] = 0; 
        (*dict_size)++;
    }

    fclose(file);
    printf("Loaded %d words into the dictionary.\n", *dict_size);
}

void check_spelling(const char *text, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    char *token;
    char text_copy[MAX_TEXT_SIZE];
    strcpy(text_copy, text);

    // Tokenize the input text
    token = strtok(text_copy, " ,.!?;\n\t");
    while (token != NULL) {
        char word[MAX_WORD_LENGTH];
        strcpy(word, token);
        to_lowercase(word);

        // Check if the word is in the dictionary
        if (!is_word_in_dictionary(word, dictionary, dict_size)) {
            printf("Misspelled: %s\n", token);
        }

        token = strtok(NULL, " ,.!?;\n\t");
    }
}

int is_word_in_dictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}