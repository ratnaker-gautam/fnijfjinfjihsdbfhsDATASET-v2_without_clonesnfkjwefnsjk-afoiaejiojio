//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000
#define SUGGESTION_COUNT 5

// Structure to hold the dictionary data
typedef struct {
    char words[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int word_count;
} Dictionary;

// Function declarations
Dictionary load_dictionary(const char *filename);
int check_word(Dictionary dict, const char *word);
void to_lower_case(char *word);
void suggest_words(Dictionary dict, const char *word);
void print_menu();

int main() {
    Dictionary dict = load_dictionary("dictionary.txt"); // Load the dictionary from a file
    char word[MAX_WORD_LENGTH];

    print_menu();

    while (1) {
        printf("Enter a word to check (or 'exit' to quit): ");
        scanf("%s", word);
        
        // Check if user wants to exit
        if (strcmp(word, "exit") == 0) {
            break;
        }

        // Process the word
        to_lower_case(word);
        if (check_word(dict, word)) {
            printf("'%s' is correctly spelled.\n", word);
        } else {
            printf("'%s' is misspelled.\n", word);
            printf("Here are some suggestions:\n");
            suggest_words(dict, word);
        }
    }

    return 0;
}

// Function to load the dictionary from a file
Dictionary load_dictionary(const char *filename) {
    Dictionary dict;
    dict.word_count = 0;
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        exit(1);
    }

    while (fgets(dict.words[dict.word_count], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character
        dict.words[dict.word_count][strcspn(dict.words[dict.word_count], "\n")] = '\0';
        dict.word_count++;
    }

    fclose(file);
    return dict;
}

// Function to check if a word is in the dictionary
int check_word(Dictionary dict, const char *word) {
    for (int i = 0; i < dict.word_count; i++) {
        if (strcmp(dict.words[i], word) == 0) {
            return 1; // Word is found in dictionary
        }
    }
    return 0; // Word is not found
}

// Function to convert a word to lower case
void to_lower_case(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

// Function to suggest similar words for a misspelled word
void suggest_words(Dictionary dict, const char *word) {
    int count = 0;
    for (int i = 0; i < dict.word_count && count < SUGGESTION_COUNT; i++) {
        if (strlen(dict.words[i]) == strlen(word)) {
            // Check if they have the same length; naive similarity check
            int diffs = 0;
            for (int j = 0; j < strlen(word); j++) {
                if (word[j] != dict.words[i][j]) {
                    diffs++;
                }
            }
            // Suggest if there is only one letter different
            if (diffs == 1) {
                printf(" - %s\n", dict.words[i]);
                count++;
            }
        }
    }
    if (count == 0) {
        printf(" - No suggestions available.\n");
    }
}

// Function to print the menu
void print_menu() {
    printf("Welcome to the C Spell Checker!\n");
    printf("This program checks the spelling of words against a simple dictionary.\n");
    printf("Type 'exit' to quit the program at any time.\n");
}