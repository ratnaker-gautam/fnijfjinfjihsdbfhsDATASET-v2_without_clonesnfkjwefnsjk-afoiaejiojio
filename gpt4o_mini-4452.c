//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 2000

// Function to load dictionary words into an array
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open dictionary file");
        exit(EXIT_FAILURE);
    }

    int word_count = 0;
    while (fgets(dictionary[word_count], MAX_WORD_LENGTH, file)) {
        // Remove trailing newline character
        dictionary[word_count][strcspn(dictionary[word_count], "\n")] = '\0';
        word_count++;
        if (word_count >= DICTIONARY_SIZE) {
            break;
        }
    }
    fclose(file);
    return word_count;
}

// Function to check if a word is spelled correctly
bool is_word_correct(const char *word, char dictionary[][MAX_WORD_LENGTH], int word_count) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return true;
        }
    }
    return false;
}

// Function to read a text file and check for spelling errors
void check_spelling(const char *filename, char dictionary[][MAX_WORD_LENGTH], int word_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open text file");
        return;
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", word) == 1) {
        // Remove punctuation at the end
        size_t len = strlen(word);
        while (len > 0 && (word[len - 1] < 'a' || word[len - 1] > 'z') && 
                         (word[len - 1] < 'A' || word[len - 1] > 'Z')) {
            word[len - 1] = '\0';
            len--;
        }
        
        // Convert word to lower case for accurate checking
        for (int i = 0; word[i]; i++) {
            word[i] = tolower(word[i]);
        }

        if (!is_word_correct(word, dictionary, word_count)) {
            printf("Misspelled word: %s\n", word);
        }
    }
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictionary_word_count = load_dictionary(argv[1], dictionary);
    
    printf("Loaded %d words from the dictionary.\n", dictionary_word_count);

    check_spelling(argv[2], dictionary, dictionary_word_count);
    
    return EXIT_SUCCESS;
}