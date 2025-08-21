//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 1000

// Function prototypes
void load_dictionary(char dictionary[][MAX_WORD_LENGTH], int *word_count);
int check_word(const char *word, char dictionary[][MAX_WORD_LENGTH], int word_count);
void to_lowercase(char *word);
void remove_punctuation(char *word);

int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int word_count = 0;

    // Load dictionary words from a file
    load_dictionary(dictionary, &word_count);

    // Open the file to check for spelling
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        perror("Could not open input.txt");
        return EXIT_FAILURE;
    }

    char word[MAX_WORD_LENGTH];
    int line_number = 1;

    printf("Spell Checking Report:\n");
    
    while (fscanf(file, "%s", word) != EOF) {
        // Check for new lines
        if (strcmp(word, "\n") == 0) {
            line_number++;
            continue;
        }

        // Remove punctuation and convert to lowercase
        remove_punctuation(word);
        to_lowercase(word);
        
        // Check if the word exists in the dictionary
        if (check_word(word, dictionary, word_count) == 0) {
            printf("Misspelled word: '%s' at line %d\n", word, line_number);
        }
    }

    fclose(file);
    return EXIT_SUCCESS;
}

// Load words from a dictionary file
void load_dictionary(char dictionary[][MAX_WORD_LENGTH], int *word_count) {
    FILE *dict_file = fopen("dictionary.txt", "r");
    if (dict_file == NULL) {
        perror("Could not open dictionary.txt");
        exit(EXIT_FAILURE);
    }
    
    while (fgets(dictionary[*word_count], MAX_WORD_LENGTH, dict_file) != NULL) {
        // Remove newline character
        dictionary[*word_count][strcspn(dictionary[*word_count], "\n")] = 0;
        (*word_count)++;
    }

    fclose(dict_file);
}

// Check if the word is in the dictionary
int check_word(const char *word, char dictionary[][MAX_WORD_LENGTH], int word_count) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Convert string to lowercase
void to_lowercase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower((unsigned char)word[i]);
    }
}

// Remove punctuation from the string
void remove_punctuation(char *word) {
    char buffer[MAX_WORD_LENGTH];
    int j = 0;

    for (int i = 0; word[i]; i++) {
        if (isalpha((unsigned char)word[i])) {
            buffer[j++] = word[i];
        }
    }
    buffer[j] = '\0';
    strcpy(word, buffer);
}