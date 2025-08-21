//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICT_SIZE 1000
#define BUFFER_SIZE 1024

// A simple function to load dictionary words into an array
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open dictionary file.\n");
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) && count < DICT_SIZE) {
        dictionary[count][strcspn(dictionary[count], "\n")] = '\0'; // Remove newline
        count++;
    }
  
    fclose(file);
    return count;
}

// A simple function to check if the word exists in the dictionary
int word_exists(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_count) {
    for (int i = 0; i < dict_count; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to process a sentence and check for spelling errors
void check_spelling(const char *sentence, char dictionary[][MAX_WORD_LENGTH], int dict_count) {
    char word[MAX_WORD_LENGTH];
    int index = 0;
  
    for (int i = 0; ; i++) {
        if (sentence[i] == ' ' || sentence[i] == '\0') {
            word[index] = '\0';
            if (index > 0 && !word_exists(word, dictionary, dict_count)) {
                printf("Misspelled: %s\n", word);
            }
            if (sentence[i] == '\0') {
                break;
            }
            index = 0; // Reset for next word
        } else {
            if (index < MAX_WORD_LENGTH - 1) {
                word[index++] = sentence[i]; // Store character in word
            }
        }
    }
}

int main() {
    char dictionary[DICT_SIZE][MAX_WORD_LENGTH];
    int dict_count = load_dictionary("dictionary.txt", dictionary);
  
    if (dict_count < 0) {
        return EXIT_FAILURE; // Error loading dictionary
    }

    char input[BUFFER_SIZE];
    printf("Enter a sentence to check for spelling errors:\n");
    if (fgets(input, BUFFER_SIZE, stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    check_spelling(input, dictionary, dict_count);
  
    return EXIT_SUCCESS;
}