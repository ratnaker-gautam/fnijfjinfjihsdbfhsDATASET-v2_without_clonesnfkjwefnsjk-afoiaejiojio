//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 10000

// Function to convert a word to lowercase
void to_lowercase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower((unsigned char)word[i]);
    }
}

// Function to load the dictionary file into an array
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open dictionary file");
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) && count < MAX_DICTIONARY_SIZE) {
        dictionary[count][strcspn(dictionary[count], "\n")] = '\0'; // Remove newline
        count++;
    }
    
    fclose(file);
    return count;
}

// Function to check if a word is in the dictionary
int check_word(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictionary_size) {
    for (int i = 0; i < dictionary_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Found
        }
    }
    return 0; // Not found
}

// Function to read words from a text file and check them against the dictionary
void spell_check(const char *text_filename, char dictionary[][MAX_WORD_LENGTH], int dictionary_size) {
    FILE *file = fopen(text_filename, "r");
    if (!file) {
        perror("Unable to open text file");
        return;
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", word) == 1) {
        // Convert word to lowercase for comparison
        to_lowercase(word);
        // Remove punctuation
        size_t len = strlen(word);
        if (len > 0 && (ispunct(word[len - 1]))) {
            word[len - 1] = '\0';
        }
        // Check the word against the dictionary
        if (!check_word(word, dictionary, dictionary_size)) {
            printf("Misspelled word: %s\n", word);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    // Check for the correct number of arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Load the dictionary
    char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictionary_size = load_dictionary(argv[1], dictionary);
    if (dictionary_size < 0) {
        return EXIT_FAILURE;
    }

    // Perform spell checking on the provided text file
    spell_check(argv[2], dictionary, dictionary_size);

    return EXIT_SUCCESS;
}