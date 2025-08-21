//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICT_SIZE 10000
#define MAX_LINE_LENGTH 256

// Structure to hold a word and its status
typedef struct {
    char word[MAX_WORD_LENGTH];
    int is_correct;
} WordEntry;

// Dictionary structure
WordEntry dictionary[MAX_DICT_SIZE];
int dict_size = 0;

// Function to load the dictionary from a file
void load_dictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open dictionary file");
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[dict_size].word, sizeof(dictionary[dict_size].word), file)) {
        // Remove newline character
        dictionary[dict_size].word[strcspn(dictionary[dict_size].word, "\n")] = '\0';
        dictionary[dict_size].is_correct = 1; // We assume it's correct
        dict_size++;
        if (dict_size >= MAX_DICT_SIZE) {
            break; // Prevent overflow
        }
    }

    fclose(file);
}

// Function to check if a word is in the dictionary
int is_word_in_dictionary(const char *word) {
    for (int i = 0; i < dict_size; i++) {
        if (strcasecmp(dictionary[i].word, word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to check and correct spelling in a text
void check_spelling(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open text file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char *word = strtok(line, " \t\n");
        while (word != NULL) {
            if (!is_word_in_dictionary(word)) {
                printf("Misspelled word: %s\n", word);
            }
            word = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
}

// Function to print usage
void print_usage(const char *program_name) {
    printf("Usage: %s <dictionary_file> <text_file>\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    load_dictionary(argv[1]);
    check_spelling(argv[2]);

    return EXIT_SUCCESS;
}