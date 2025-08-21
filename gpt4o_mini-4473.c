//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Function to read words from a dictionary file into an array
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) != NULL && count < DICTIONARY_SIZE) {
        dictionary[count][strcspn(dictionary[count], "\n")] = '\0'; // Remove newline
        count++;
    }
    fclose(file);
    return count;
}

// Function to check if a word exists in the dictionary
bool is_word_in_dictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictionary_count) {
    for (int i = 0; i < dictionary_count; i++) {
        if (strcasecmp(word, dictionary[i]) == 0) {
            return true; // Found
        }
    }
    return false; // Not found
}

// Function to suggest similar words (within a distance of 1)
void suggest_words(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictionary_count) {
    printf("Suggestions for '%s':\n", word);
    
    for (int i = 0; i < dictionary_count; i++) {
        if (strlen(dictionary[i]) == strlen(word)) {
            int differences = 0;
            for (int j = 0; j < strlen(word); j++) {
                if (word[j] != dictionary[i][j]) {
                    differences++;
                }
            }
            if (differences == 1) {
                printf(" - %s\n", dictionary[i]);
            }
        }
    }
}

// Main spell checking function
void spell_check(const char *filename, char dictionary[][MAX_WORD_LENGTH], int dictionary_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file for spell checking: %s\n", filename);
        return;
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word) != EOF) {
        if (!is_word_in_dictionary(word, dictionary, dictionary_count)) {
            printf("The word '%s' is not in the dictionary.\n", word);
            suggest_words(word, dictionary, dictionary_count);
        }
    }
    fclose(file);
}

// Function to create an imaginative mystique around the process
void enlighten_user() {
    printf("Ah, dear reader, the pursuit of lexical accuracy is akin to a thrilling chase through London's fog.\n");
    printf("Each misspelled word is but a faint clue that leads us close to the truth of eloquent expression.\n");
    printf("As I, Sherlock Holmes, pair every inexact term with linguistic precision, let us untangle this web of wrongful letters.\n");
    printf("Prepare your mind, for the journey begins now...\n");
}

int main() {
    // Load the dictionary
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictionary_count = load_dictionary("dictionary.txt", dictionary);
    if (dictionary_count == -1) {
        return EXIT_FAILURE; // Error already handled
    }

    // Enlightenment to encourage the user
    enlighten_user();

    // Spell check the target text
    spell_check("text_to_check.txt", dictionary, dictionary_count);

    return EXIT_SUCCESS;
}