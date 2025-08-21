//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_DICT_SIZE 10000

// Function prototypes
void load_dictionary(char dictionary[][MAX_WORD_LEN], int *dict_size);
void to_lowercase(char *str);
int is_correct_word(char *word, char dictionary[][MAX_WORD_LEN], int dict_size);
void get_suggestions(char *word, char dictionary[][MAX_WORD_LEN], int dict_size);

int main() {
    char dictionary[MAX_DICT_SIZE][MAX_WORD_LEN];
    int dict_size = 0;
    char input_string[256];
    
    // Load the dictionary
    load_dictionary(dictionary, &dict_size);

    printf("Welcome to the Spell Checker! Type a sentence (end with '.'): \n");
    
    // Read input until the user types a period.
    while (1) {
        fgets(input_string, sizeof(input_string), stdin);
        if (input_string[0] == '.' && input_string[1] == '\n') {
            break; // Exit on period.
        }

        char *word = strtok(input_string, " \n");
        while (word != NULL) {
            char lower_word[MAX_WORD_LEN];
            to_lowercase(word);
            strncpy(lower_word, word, MAX_WORD_LEN);

            if (!is_correct_word(lower_word, dictionary, dict_size)) {
                printf("'%s' is misspelled. Suggestions: ", lower_word);
                get_suggestions(lower_word, dictionary, dict_size);
                printf("\n");
            }
            word = strtok(NULL, " \n");
        }
    }

    printf("Thank you for using the Spell Checker! Goodbye!\n");
    return 0;
}

// Loads a simple dictionary of words from a file
void load_dictionary(char dictionary[][MAX_WORD_LEN], int *dict_size) {
    FILE *file = fopen("dictionary.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open dictionary file.\n");
        exit(EXIT_FAILURE);
    }
    
    while (fgets(dictionary[*dict_size], MAX_WORD_LEN, file) != NULL) {
        to_lowercase(dictionary[*dict_size]);
        dictionary[*dict_size][strcspn(dictionary[*dict_size], "\n")] = '\0'; // Strip newline
        (*dict_size)++;
    }
    fclose(file);
}

// Convert string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Check if the given word is in the dictionary
int is_correct_word(char *word, char dictionary[][MAX_WORD_LEN], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Get suggestions for a misspelled word
void get_suggestions(char *word, char dictionary[][MAX_WORD_LEN], int dict_size) {
    int suggestions_count = 0;
    for (int i = 0; i < dict_size && suggestions_count < 5; i++) {
        if (strstr(dictionary[i], word) != NULL) {
            printf("%s ", dictionary[i]);
            suggestions_count++;
        }
    }
    if (suggestions_count == 0) {
        printf("No suggestions available.");
    }
}