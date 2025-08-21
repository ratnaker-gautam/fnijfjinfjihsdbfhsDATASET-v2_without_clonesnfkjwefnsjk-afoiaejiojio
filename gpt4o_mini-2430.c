//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 1000
#define MAX_LINE_LENGTH 1024

// Function to load words into the dictionary
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open dictionary file %s\n", filename);
        return 0;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) && count < DICTIONARY_SIZE) {
        // Remove newline character if present
        size_t len = strlen(dictionary[count]);
        if (len > 0 && dictionary[count][len - 1] == '\n') {
            dictionary[count][len - 1] = '\0';
        }
        count++;
    }

    fclose(file);
    return count;  // Return the number of words loaded
}

// Function to check if a word is in the dictionary
int is_word_in_dictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcasecmp(dictionary[i], word) == 0) {  // Case-insensitive comparison
            return 1;  // Word found
        }
    }
    return 0;  // Word not found
}

// Function to spell check a text file
void spell_check_file(const char *filename, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for reading\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    printf("Spell checking the file: %s\n", filename);
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        char *token = strtok(line, " ,.!?;");
        while (token != NULL) {
            if (!is_word_in_dictionary(token, dictionary, dict_size)) {
                printf("Misspelled word: %s\n", token);
            }
            token = strtok(NULL, " ,.!?;");
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dict_size = load_dictionary(argv[1], dictionary);
    if (dict_size == 0) {
        return EXIT_FAILURE;  // Failed to load dictionary
    }

    spell_check_file(argv[2], dictionary, dict_size);

    return EXIT_SUCCESS;
}