//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Function to clean and format a word
void format_word(char *word) {
    // Convert to lowercase
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }

    // Remove punctuation from the end
    int len = strlen(word);
    while (len > 0 && ispunct(word[len - 1])) {
        word[len - 1] = '\0';
        len--;
    }
}

// Function to load dictionary words into an array
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open dictionary file");
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file)) {
        format_word(dictionary[count]);
        count++;
    }

    fclose(file);
    return count;
}

// Function to check if a word is in the dictionary
int is_word_in_dictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_count) {
    for (int i = 0; i < dict_count; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Main spell-checking function
void spell_check(const char *text_filename, char dictionary[][MAX_WORD_LENGTH], int dict_count) {
    FILE *file = fopen(text_filename, "r");
    if (!file) {
        perror("Could not open text file");
        return;
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word) != EOF) {
        format_word(word);
        if (!is_word_in_dictionary(word, dictionary, dict_count)) {
            printf("Misspelled word: %s\n", word);
        }
    }

    fclose(file);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return 1;
    }

    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dict_count = load_dictionary(argv[1], dictionary);
    if (dict_count < 0) {
        return 1; // Error loading dictionary
    }

    spell_check(argv[2], dictionary, dict_count);
    return 0;
}