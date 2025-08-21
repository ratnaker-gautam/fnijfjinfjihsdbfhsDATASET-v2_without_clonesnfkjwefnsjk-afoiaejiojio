//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WORD_LEN 100
#define DICT_SIZE 10000
#define MAX_SUGGESTIONS 5

char dictionary[DICT_SIZE][WORD_LEN];
int dict_word_count = 0;

// Function prototypes
void load_dictionary(const char *filename);
int check_word(const char *word);
void suggest_words(const char *word);
void to_lower_case(char *word);

int main() {
    char input[WORD_LEN];
    
    // Load the dictionary from a file
    load_dictionary("dictionary.txt");
    
    printf("Welcome to the Spell Checker!\n");
    printf("Enter words to check (type 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        fgets(input, WORD_LEN, stdin);
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break; // Exit the loop on 'exit'
        }

        to_lower_case(input);
        
        if (check_word(input)) {
            printf("'%s' is spelled correctly!\n", input);
        } else {
            printf("'%s' is misspelled.\n", input);
            printf("Suggestions:\n");
            suggest_words(input);
        }
    }
    
    printf("Thank you for using the Spell Checker!\n");
    return 0;
}

// Function to load dictionary from a file
void load_dictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open dictionary file.\n");
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[dict_word_count], WORD_LEN, file) && dict_word_count < DICT_SIZE) {
        dictionary[dict_word_count][strcspn(dictionary[dict_word_count], "\n")] = 0; // Remove newline
        dict_word_count++;
    }

    fclose(file);
}

// Function to convert a string to lowercase
void to_lower_case(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

// Function to check if the word exists in the dictionary
int check_word(const char *word) {
    for (int i = 0; i < dict_word_count; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to suggest similar words based on edit distance
void suggest_words(const char *word) {
    int suggestions = 0;
    
    for (int i = 0; i < dict_word_count && suggestions < MAX_SUGGESTIONS; i++) {
        int distance = 0; // Edit distance
        int len1 = strlen(word);
        int len2 = strlen(dictionary[i]);
        
        // Simple edit distance calculation (insertions, deletions, substitutions allowed)
        if (len1 == len2) {
            for (int j = 0; j < len1; j++) {
                if (word[j] != dictionary[i][j]) {
                    distance++;
                }
            }
        } else {
            distance = abs(len1 - len2); // Rough distance
        }

        // If similar, suggest the word
        if (distance <= 2) {
            printf("- %s\n", dictionary[i]);
            suggestions++;
        }
    }

    if (suggestions == 0) {
        printf("No suggestions available.\n");
    }
}