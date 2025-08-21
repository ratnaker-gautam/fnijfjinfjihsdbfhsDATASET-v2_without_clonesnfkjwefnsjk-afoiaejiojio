//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_DICT_SIZE 1000
#define MAX_MISSPELLINGS 10

// Structure to hold the dictionary word and its associated data
typedef struct {
    char word[MAX_WORD_LEN];
} Dictionary;

// Enumeration for error codes
typedef enum {
    SUCCESS,
    FILE_NOT_FOUND,
    DICT_OVERFLOW,
    MAX_SIZE_EXCEEDED
} ErrorCode;

// Dictionary to hold words
Dictionary dictionary[MAX_DICT_SIZE];
int dict_size = 0;

// Function to load the dictionary from a file
ErrorCode load_dictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return FILE_NOT_FOUND;
    }

    while (fgets(dictionary[dict_size].word, MAX_WORD_LEN, file)) {
        dictionary[dict_size].word[strcspn(dictionary[dict_size].word, "\n")] = 0; // Remove trailing newline
        dict_size++;
        if (dict_size >= MAX_DICT_SIZE) {
            fclose(file);
            return DICT_OVERFLOW;
        }
    }
    
    fclose(file);
    return SUCCESS;
}

// Function to check if a word is in the dictionary
int is_word_in_dict(const char *word) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to handle spell checking
void spell_check(const char *input) {
    char *token;
    char *input_copy = strdup(input);
    char *delimiter = " ,.;!?\n";

    token = strtok(input_copy, delimiter);
    printf("*** SHOCKING SPELL CHECK RESULTS ***\n");
    
    int misspell_count = 0;

    while (token != NULL) {
        if (!is_word_in_dict(token)) {
            printf("WOW! The word '%s' is NOT in the dictionary!\n", token);
            misspell_count++;
        }
        token = strtok(NULL, delimiter);
    }

    if (misspell_count == 0) {
        printf("All words are correct! Amazing!\n");
    } else {
        printf("Total misspelled words: %d. Yikes!\n", misspell_count);
    }

    free(input_copy);
}

// Function to read user input to check spelling
void get_input_and_check() {
    char input[1024];

    printf("Enter a line of text to check for spelling (type 'exit' to quit):\n");
    while (1) {
        fgets(input, sizeof(input), stdin);
        if (strncmp(input, "exit", 4) == 0) {
            break; // Exit command
        }

        spell_check(input);
        printf("\nEnter another line of text:\n");
    }
}

// Main function
int main() {
    const char *dict_file = "dictionary.txt"; // Make sure to have this file
    ErrorCode result;

    result = load_dictionary(dict_file);
    if (result == FILE_NOT_FOUND) {
        printf("Oh no! Could not find the dictionary file '%s'.\n", dict_file);
        return EXIT_FAILURE;
    } else if (result == DICT_OVERFLOW) {
        printf("Warning! Dictionary size exceeded! Some words are lost in space!\n");
    }

    printf("Loaded %d words into the dictionary! Let's check your spelling!\n", dict_size);
    get_input_and_check();
    
    return EXIT_SUCCESS;
}