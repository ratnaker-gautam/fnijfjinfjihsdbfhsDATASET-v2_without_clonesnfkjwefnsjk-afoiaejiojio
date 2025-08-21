//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024
#define DICTIONARY_SIZE 10000

char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
int dictionary_size = 0;

// Function to load the dictionary file
void load_dictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open dictionary file");
        exit(EXIT_FAILURE);
    }
    
    while (fgets(dictionary[dictionary_size], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character
        dictionary[dictionary_size][strcspn(dictionary[dictionary_size], "\n")] = '\0';
        dictionary_size++;
    }

    fclose(file);
}

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if the word is in the dictionary
int is_word_in_dictionary(const char *word) {
    for (int i = 0; i < dictionary_size; i++) {
        if (strcmp(dictionary[i], word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to extract words from a line
void extract_words(const char *line) {
    char word[MAX_WORD_LENGTH];
    int word_length = 0;

    for (int i = 0; line[i] != '\0'; i++) {
        if (isalnum(line[i])) {
            word[word_length++] = line[i];
        } else {
            if (word_length > 0) {
                word[word_length] = '\0';  // Null-terminate the word
                to_lowercase(word);
                if (!is_word_in_dictionary(word)) {
                    printf("Misspelled word: %s\n", word);
                }
                word_length = 0; // Reset for next word
            }
        }
    }

    // Check for the last word in line if there's no punctuation after it
    if (word_length > 0) {
        word[word_length] = '\0';
        to_lowercase(word);
        if (!is_word_in_dictionary(word)) {
            printf("Misspelled word: %s\n", word);
        }
    }
}

// Main function to read text and check spelling
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary-file> <text-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    load_dictionary(argv[1]);

    FILE *text_file = fopen(argv[2], "r");
    if (text_file == NULL) {
        perror("Could not open text file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), text_file)) {
        extract_words(line);
    }

    fclose(text_file);

    return EXIT_SUCCESS;
}