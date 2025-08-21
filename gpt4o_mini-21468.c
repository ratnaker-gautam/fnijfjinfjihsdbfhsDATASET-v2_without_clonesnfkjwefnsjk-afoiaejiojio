//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000
#define BUFFER_SIZE 1024

// Function to convert a string to lowercase
void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to load the dictionary into an array of strings
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file)) {
        // Remove newline character and convert to lowercase
        dictionary[count][strcspn(dictionary[count], "\n")] = '\0';
        to_lower(dictionary[count]);
        count++;
    }
    fclose(file);
    return count;
}

// Function to check if a word exists in the dictionary
int is_word_in_dictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // word found
        }
    }
    return 0; // word not found
}

// Function to read a file and check for spelling errors
void check_spelling(const char *filename, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        return;
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, " \n");
        while (token) {
            char word[MAX_WORD_LENGTH];
            // Remove punctuation from the word
            int j = 0;
            for (int i = 0; token[i]; i++) {
                if (isalpha((unsigned char)token[i])) {
                    word[j++] = token[i];
                }
            }
            word[j] = '\0';

            // Check if the word is in the dictionary
            if (strlen(word) > 0 && !is_word_in_dictionary(word, dictionary, dict_size)) {
                printf("Misspelled word: %s\n", word);
            }
            token = strtok(NULL, " \n");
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
    if (dict_size < 0) {
        return EXIT_FAILURE;
    }

    check_spelling(argv[2], dictionary, dict_size);
    return EXIT_SUCCESS;
}