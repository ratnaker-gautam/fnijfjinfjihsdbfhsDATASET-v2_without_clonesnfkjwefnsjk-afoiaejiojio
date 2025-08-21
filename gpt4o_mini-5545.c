//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000
#define DICTIONARY_SIZE 10000

char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
int dictionary_word_count = 0;

void load_dictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open dictionary file");
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[dictionary_word_count], MAX_WORD_LENGTH, file) != NULL) {
        dictionary[dictionary_word_count][strcspn(dictionary[dictionary_word_count], "\n")] = 0; // remove newline
        dictionary_word_count++;
    }

    fclose(file);
}

int is_word_in_dictionary(const char *word) {
    for (int i = 0; i < dictionary_word_count; i++) {
        if (strcasecmp(dictionary[i], word) == 0) {
            return 1; // Word found in dictionary
        }
    }
    return 0; // Word not found
}

void suggest_corrections(const char *word) {
    printf("Suggestions for \"%s\":\n", word);
    for (int i = 0; i < dictionary_word_count; i++) {
        if (strncmp(dictionary[i], word, 3) == 0) {
            printf(" - %s\n", dictionary[i]);
        }
    }
}

void check_spelling(const char *input_file) {
    FILE *file = fopen(input_file, "r");
    if (!file) {
        perror("Failed to open input file");
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word) != EOF) {
        // Strip punctuation from the word
        char stripped_word[MAX_WORD_LENGTH];
        int j = 0;
        
        for (int i = 0; word[i] != '\0'; i++) {
            if (isalpha(word[i])) {
                stripped_word[j++] = tolower(word[i]);
            }
        }
        stripped_word[j] = '\0';

        if (!is_word_in_dictionary(stripped_word)) {
            printf("Misspelled word: %s\n", stripped_word);
            suggest_corrections(stripped_word);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    load_dictionary(argv[1]);
    check_spelling(argv[2]);

    return EXIT_SUCCESS;
}