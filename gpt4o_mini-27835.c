//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Function prototypes
void load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *dict_size);
int check_word(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_size);
void suggest_words(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_size);
void trim_newline(char *str);

int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dict_size = 0;

    // Load dictionary from a text file
    load_dictionary("dictionary.txt", dictionary, &dict_size);

    char input[MAX_WORD_LENGTH];
    printf("Enter a word to check (or 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        trim_newline(input); // Remove trailing newline character

        if (strcmp(input, "exit") == 0) {
            break; // Exit the program
        }

        // Check if the word exists in the dictionary
        if (check_word(input, dictionary, dict_size)) {
            printf("\"%s\" is spelled correctly!\n", input);
        } else {
            printf("\"%s\" is misspelled!\n", input);
            printf("Suggestions: ");
            suggest_words(input, dictionary, dict_size);
        }
    }

    return 0;
}

// Load dictionary words from a file into an array
void load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *dict_size) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening dictionary file!\n");
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[*dict_size], sizeof(dictionary[0]), file) != NULL) {
        trim_newline(dictionary[*dict_size]); // Clean the newline
        (*dict_size)++;
        if (*dict_size >= DICTIONARY_SIZE) {
            fprintf(stderr, "Dictionary size limit reached!\n");
            break;
        }
    }
    fclose(file);
}

// Check if a word exists in the dictionary
int check_word(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word exists
        }
    }
    return 0; // Word does not exist
}

// Suggest words based on a simple edit distance (insertion, deletion, substitution, transposition)
void suggest_words(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        // Checking for simple edits - This can be enhanced for real usage
        if (abs((int)strlen(word) - (int)strlen(dictionary[i])) <= 1) {
            if (strstr(dictionary[i], word) || strstr(word, dictionary[i])) {
                printf("%s ", dictionary[i]);
            }
        }
    }
    printf("\n");
}

// Trim newline character from string
void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0'; // Replace newline with null terminator
    }
}