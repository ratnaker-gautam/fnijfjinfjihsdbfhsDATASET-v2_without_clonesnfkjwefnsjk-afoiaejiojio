//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORD_LENGTH 50
#define MAX_DICTIONARY_SIZE 10000

// Function to check if a word is a valid English word
int is_word_valid(char *word) {
    int i, j;
    for (i = 0; word[i] != '\0'; i++) {
        if (!((word[i] >= 'a' && word[i] <= 'z') || (word[i] >= 'A' && word[i] <= 'Z')) &&
                !((word[i] >= '0' && word[i] <= '9'))) {
            return 0;
        }
    }
    return 1;
}

// Function to check the spelling of a word
int check_spelling(char *word) {
    int i, j, k;
    char *dict[MAX_DICTIONARY_SIZE];
    int dict_size = 0;

    // Initialize the dictionary with a list of common English words
    dict[dict_size++] = "the";
    dict[dict_size++] = "a";
    dict[dict_size++] = "and";
    dict[dict_size++] = "in";
    dict[dict_size++] = "is";
    dict[dict_size++] = "it";
    dict[dict_size++] = "of";
    dict[dict_size++] = "on";
    dict[dict_size++] = "that";
    dict[dict_size++] = "with";

    // Check the spelling of the word by comparing it to the words in the dictionary
    for (i = 0; i < dict_size; i++) {
        for (j = 0; dict[i][j] != '\0'; j++) {
            if (word[j] != dict[i][j]) {
                // If there is a difference, check if the difference is a typo
                for (k = 0; k < j; k++) {
                    if (word[k] == dict[i][k]) {
                        // If the difference is a typo, return 1 (valid word)
                        return 1;
                    }
                }
                // If there is no typo, return 0 (invalid word)
                return 0;
            }
        }
    }
    // If the word is not found in the dictionary, return 0 (invalid word)
    return 0;
}

int main() {
    char word[MAX_WORD_LENGTH];
    int result;

    // Ask the user for a word to check
    printf("Enter a word to check the spelling: ");
    fgets(word, MAX_WORD_LENGTH, stdin);

    // Check the spelling of the word
    result = check_spelling(word);

    // Print the result
    if (result) {
        printf("The word is spelled correctly.\n");
    } else {
        printf("The word is not spelled correctly.\n");
    }

    return 0;
}