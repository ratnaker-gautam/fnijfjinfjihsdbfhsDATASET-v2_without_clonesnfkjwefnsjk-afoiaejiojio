//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 10000
#define DICTIONARY_SIZE 10000

// Function to convert a word to lowercase
void to_lowercase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower((unsigned char) word[i]);
    }
}

// Function to check if the word exists in the dictionary
int check_word(const char *word, const char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found in dictionary
        }
    }
    return 0; // Word not found
}

// Function to load the dictionary from a file
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open dictionary file");
        exit(EXIT_FAILURE);
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) && count < DICTIONARY_SIZE) {
        // Remove newline character
        dictionary[count][strcspn(dictionary[count], "\n")] = '\0';
        to_lowercase(dictionary[count]);
        count++;
    }
    
    fclose(file);
    return count; // Return number of words loaded
}

// Function to read input text and check spelling
void check_spelling(const char *input_file, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    FILE *file = fopen(input_file, "r");
    if (!file) {
        perror("Could not open input file");
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word) != EOF) {
        to_lowercase(word);
        if (!check_word(word, dictionary, dict_size)) {
            printf("Misspelled word: %s\n", word);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary file> <input file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dict_size = load_dictionary(argv[1], dictionary);

    printf("Loaded %d words from the dictionary.\n", dict_size);
    check_spelling(argv[2], dictionary, dict_size);

    return EXIT_SUCCESS;
}