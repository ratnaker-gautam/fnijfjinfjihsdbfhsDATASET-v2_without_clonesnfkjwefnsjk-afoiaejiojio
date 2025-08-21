//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

// Function prototypes
void to_lowercase(char *word);
int is_word_valid(char *word);
int find_word_index(char words[][MAX_WORD_LENGTH], const char *word, int num_words);

// Main function - the starting gateway to word frequency analysis
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return 1;
    }

    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int frequencies[MAX_WORDS] = {0}; // Initialize frequency array
    int num_words = 0;
    char current_word[MAX_WORD_LENGTH];

    // Curious until the end of the file? Let's discover all the words!
    while (fscanf(file, "%49s", current_word) == 1) {
        to_lowercase(current_word); // Normalize to lowercase
        if (is_word_valid(current_word)) { // Validate if it's a word
            int index = find_word_index(words, current_word, num_words);
            if (index == -1) { // New word found
                if (num_words < MAX_WORDS) { // Do we still have space for more words?
                    strcpy(words[num_words], current_word);
                    frequencies[num_words] = 1; // First occurrence
                    num_words++;
                } else {
                    printf("Maximum word limit reached!\n");
                }
            } else { // Word already found, increment frequency
                frequencies[index]++;
            }
        }
    }

    fclose(file); // Close the file; we've learned enough for now

    // Let's present the findings in an inquisitive manner
    printf("Word Frequency Analysis:\n");
    for (int i = 0; i < num_words; i++) {
        printf("The word '%s' appears %d times.\n", words[i], frequencies[i]);
    }

    return 0;
}

// Helper functions
void to_lowercase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]); // Asking nicely for lower case!
    }
}

int is_word_valid(char *word) {
    // Check if the word contains alphabetic characters only
    for (int i = 0; word[i]; i++) {
        if (!isalpha(word[i])) {
            return 0; // Not a valid word
        }
    }
    return 1; // Valid word found
}

int find_word_index(char words[][MAX_WORD_LENGTH], const char *word, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i], word) == 0) {
            return i; // Word exists, return its index
        }
    }
    return -1; // Word not found
}