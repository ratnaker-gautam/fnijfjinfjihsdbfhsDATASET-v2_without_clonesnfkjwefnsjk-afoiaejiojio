//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 256
#define MAX_DICTIONARY_SIZE 10000

// Structure to store words and their frequencies
typedef struct {
    char *word;
    int frequency;
} word_t;

// Function to check if a word is in the dictionary
int is_word_in_dict(word_t *dict, int dict_size, char *word);

// Function to check if a word is misspelled
int is_word_misspelled(word_t *dict, int dict_size, char *word);

// Function to recursively check if a word is misspelled
int recursive_check_misspelling(word_t *dict, int dict_size, char *word);

// Main function
int main() {
    // Initialize dictionary with 10000 common words
    word_t dict[MAX_DICTIONARY_SIZE];
    int i;
    for (i = 0; i < MAX_DICTIONARY_SIZE; i++) {
        dict[i].word = "word";
        dict[i].frequency = 1;
    }

    // Check if the user input is a word in the dictionary
    char user_input[MAX_WORD_LENGTH];
    printf("Enter a word: ");
    fgets(user_input, MAX_WORD_LENGTH, stdin);
    int is_word_in_dict_result = is_word_in_dict(dict, MAX_DICTIONARY_SIZE, user_input);

    // Check if the user input is misspelled
    int is_word_misspelled_result = is_word_misspelled(dict, MAX_DICTIONARY_SIZE, user_input);

    // Recursively check if the user input is misspelled
    if (is_word_misspelled_result == 0) {
        int is_word_misspelled_recursively = recursive_check_misspelling(dict, MAX_DICTIONARY_SIZE, user_input);
        if (is_word_misspelled_recursively == 1) {
            printf("The word is misspelled.\n");
        } else {
            printf("The word is spelled correctly.\n");
        }
    } else {
        printf("The word is not in the dictionary.\n");
    }

    return 0;
}

// Function to check if a word is in the dictionary
int is_word_in_dict(word_t *dict, int dict_size, char *word) {
    int i;
    for (i = 0; i < dict_size; i++) {
        if (strcmp(dict[i].word, word) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a word is misspelled
int is_word_misspelled(word_t *dict, int dict_size, char *word) {
    int i;
    for (i = 0; i < dict_size; i++) {
        if (strcmp(dict[i].word, word) != 0) {
            continue;
        }
        // Check if the word is misspelled by comparing its length with the length of the correct word
        if (strlen(word) != strlen(dict[i].word)) {
            return 1;
        }
        // Check if the word is misspelled by comparing its characters with the characters of the correct word
        for (int j = 0; j < strlen(word); j++) {
            if (word[j] != dict[i].word[j]) {
                return 1;
            }
        }
        return 0;
    }
    return 0;
}

// Function to recursively check if a word is misspelled
int recursive_check_misspelling(word_t *dict, int dict_size, char *word) {
    int i;
    for (i = 0; i < dict_size; i++) {
        if (strcmp(dict[i].word, word) == 0) {
            return 0;
        }
        if (is_word_misspelled(dict, dict_size, word) == 1) {
            return 1;
        }
        if (recursive_check_misspelling(dict, dict_size, word) == 1) {
            return 1;
        }
    }
    return 0;
}