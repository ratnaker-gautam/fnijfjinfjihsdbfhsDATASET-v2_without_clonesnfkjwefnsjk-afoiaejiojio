//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Function prototypes
void load_dictionary(char *filename, char dictionary[][MAX_WORD_LENGTH], int *word_count);
int is_word_in_dictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int word_count);
void check_spelling(const char *input_file, char dictionary[][MAX_WORD_LENGTH], int word_count);
void to_lowercase(char *str);

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <dictionary_file> <input_file>\n", argv[0]);
        return 1;
    }

    char dictionary[MAX_WORDS][MAX_WORD_LENGTH];
    int word_count = 0;

    // Load the dictionary
    load_dictionary(argv[1], dictionary, &word_count);
    
    // Check spelling of the input file
    check_spelling(argv[2], dictionary, word_count);

    return 0;
}

// Load words from the dictionary file
void load_dictionary(char *filename, char dictionary[][MAX_WORD_LENGTH], int *word_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening dictionary file");
        exit(EXIT_FAILURE);
    }
    
    while (fgets(dictionary[*word_count], MAX_WORD_LENGTH, file) != NULL) {
        to_lowercase(dictionary[*word_count]);
        // Remove newline character
        dictionary[*word_count][strcspn(dictionary[*word_count], "\n")] = 0;
        (*word_count)++;
        
        if (*word_count >= MAX_WORDS) {
            break; // Limit to MAX_WORDS
        }
    }
    
    fclose(file);
}

// Check if a word is in the dictionary
int is_word_in_dictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int word_count) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Check the spelling in the input file and report errors
void check_spelling(const char *input_file, char dictionary[][MAX_WORD_LENGTH], int word_count) {
    FILE *file = fopen(input_file, "r");
    if (file == NULL) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word) != EOF) {
        to_lowercase(word);
        if (!is_word_in_dictionary(word, dictionary, word_count)) {
            printf("Misspelled word: %s\n", word);
        }
    }

    fclose(file);
}

// Convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] + ('a' - 'A');
        }
    }
}