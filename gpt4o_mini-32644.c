//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 10000

// Function prototypes
void load_dictionary(const char *filename, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int *word_count);
int is_word_in_dictionary(const char *word, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int word_count);
void to_lowercase(char *str);

int main() {
    char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int word_count = 0;
    char input_word[MAX_WORD_LENGTH];

    // Load the dictionary from a file
    load_dictionary("dictionary.txt", dictionary, &word_count);
    
    printf("Welcome to the Spell Checker!\n");
    printf("Enter words to check their spelling (type 'exit' to quit):\n");

    while (1) {
        printf("\nEnter a word: ");
        if (fgets(input_word, sizeof(input_word), stdin) == NULL) {
            perror("Error reading input");
            continue;
        }
        
        // Remove newline character if present
        input_word[strcspn(input_word, "\n")] = 0;

        // Exit condition
        if (strcmp(input_word, "exit") == 0) {
            break;
        }

        // Convert to lower case for uniform checking
        to_lowercase(input_word);

        // Check if the word is in the dictionary
        if (is_word_in_dictionary(input_word, dictionary, word_count)) {
            printf("'%s' is spelled correctly.\n", input_word);
        } else {
            printf("'%s' is spelled incorrectly.\n", input_word);
        }
    }

    printf("Thank you for using the Spell Checker! Goodbye!\n");
    return 0;
}

void load_dictionary(const char *filename, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int *word_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open dictionary file");
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[*word_count], sizeof(dictionary[0]), file)) {
        // Remove newline character if present
        dictionary[*word_count][strcspn(dictionary[*word_count], "\n")] = 0;
        (*word_count)++;
        if (*word_count >= MAX_DICTIONARY_SIZE) {
            break;
        }
    }

    fclose(file);
    printf("Loaded %d words into the dictionary.\n", *word_count);
}

int is_word_in_dictionary(const char *word, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int word_count) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}