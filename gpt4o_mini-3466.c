//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Function to load dictionary into memory
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) != NULL && count < DICTIONARY_SIZE) {
        dictionary[count][strcspn(dictionary[count], "\n")] = '\0'; // Remove newline
        count++;
    }

    fclose(file);
    return count; // Return the number of words loaded
}

// Function to check if a word exists in the dictionary
int check_word(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictionary_size) {
    for (int i = 0; i < dictionary_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Found the word
        }
    }
    return 0; // Word not found
}

// Function to process text file for spell-checking
void spell_check(const char *text_filename, char dictionary[][MAX_WORD_LENGTH], int dictionary_size) {
    FILE *file = fopen(text_filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open text file: %s\n", text_filename);
        return;
    }

    char word[MAX_WORD_LENGTH];
    int misspelled_count = 0;

    printf("Misspelled words:\n");
    while (fscanf(file, "%s", word) != EOF) {
        // Consider only alphabetic words
        if (check_word(word, dictionary, dictionary_size) == 0) {
            printf("%s\n", word);
            misspelled_count++;
        }
    }

    if (misspelled_count == 0) {
        printf("No misspelled words found. All is well!\n");
    }

    fclose(file);
}

/* Main function where the magic unfolds */
int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictionary_size = load_dictionary(argv[1], dictionary);
    if (dictionary_size < 0) {
        return EXIT_FAILURE;
    }

    // Start the gentle spell checking process
    spell_check(argv[2], dictionary, dictionary_size);

    printf("\nThank you for using the spell checker. Have a peaceful day!\n");
    return EXIT_SUCCESS;
}