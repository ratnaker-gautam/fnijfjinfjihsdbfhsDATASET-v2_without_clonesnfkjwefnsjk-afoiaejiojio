//Code Llama-13B DATASET v1.0 Category: Spell checking ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 32
#define MAX_DICTIONARY_SIZE 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} DictionaryEntry;

int main(void) {
    DictionaryEntry dictionary[MAX_DICTIONARY_SIZE];
    char input[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i, j;

    // Load dictionary
    for (i = 0; i < MAX_DICTIONARY_SIZE; i++) {
        scanf("%s", dictionary[i].word);
        dictionary[i].frequency = 1;
    }

    // Take input
    while (scanf("%s", input) == 1) {
        // Check for misspellings
        for (i = 0; i < strlen(input); i++) {
            // Check if the word is in the dictionary
            if (is_word_in_dictionary(input, dictionary)) {
                break;
            }

            // Check for one character substitutions
            for (j = 0; j < strlen(input); j++) {
                if (input[j] != ' ') {
                    input[j] = (input[j] - 'a' + 1) % 26 + 'a';
                    if (is_word_in_dictionary(input, dictionary)) {
                        break;
                    }
                    input[j] = (input[j] - 'a' - 1) % 26 + 'a';
                    if (is_word_in_dictionary(input, dictionary)) {
                        break;
                    }
                }
            }

            // Check for one character insertions
            for (j = 0; j < strlen(input); j++) {
                if (input[j] != ' ') {
                    input[j] = (input[j] - 'a' + 1) % 26 + 'a';
                    if (is_word_in_dictionary(input, dictionary)) {
                        break;
                    }
                    input[j] = (input[j] - 'a' - 1) % 26 + 'a';
                    if (is_word_in_dictionary(input, dictionary)) {
                        break;
                    }
                }
            }

            // Check for one character deletions
            for (j = 0; j < strlen(input); j++) {
                if (input[j] != ' ') {
                    input[j] = (input[j] - 'a' + 1) % 26 + 'a';
                    if (is_word_in_dictionary(input, dictionary)) {
                        break;
                    }
                    input[j] = (input[j] - 'a' - 1) % 26 + 'a';
                    if (is_word_in_dictionary(input, dictionary)) {
                        break;
                    }
                }
            }
        }

        // If the word is not in the dictionary, print an error message
        if (!is_word_in_dictionary(input, dictionary)) {
            printf("Error: '%s' is not a valid word.\n", input);
        }
    }

    return 0;
}

// Function to check if a word is in the dictionary
int is_word_in_dictionary(char *word, DictionaryEntry *dictionary) {
    int i;
    for (i = 0; i < MAX_DICTIONARY_SIZE; i++) {
        if (strcmp(word, dictionary[i].word) == 0) {
            return 1;
        }
    }
    return 0;
}