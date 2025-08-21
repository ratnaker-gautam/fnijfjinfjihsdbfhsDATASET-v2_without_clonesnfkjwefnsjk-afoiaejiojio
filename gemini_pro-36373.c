//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

// Dictionary of known words
char* dictionary[MAX_WORDS];

// Number of words in the dictionary
int num_words = 0;

// Load the dictionary from a file
void load_dictionary(char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening dictionary file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, fp) != NULL) {
        // Remove the newline character from the end of the word
        line[strcspn(line, "\n")] = '\0';

        // Add the word to the dictionary
        dictionary[num_words++] = strdup(line);
    }

    fclose(fp);
}

// Check if a word is in the dictionary
int is_in_dictionary(char* word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

// Spell check a document
void spell_check(char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening document file");
        exit(EXIT_FAILURE);
    }

    char line[1000];
    while (fgets(line, 1000, fp) != NULL) {
        // Tokenize the line into words
        char* words[100];
        int num_words = 0;
        char* word = strtok(line, " ");
        while (word != NULL) {
            words[num_words++] = word;
            word = strtok(NULL, " ");
        }

        // Check each word in the line
        for (int i = 0; i < num_words; i++) {
            // Remove punctuation from the word
            char* word_without_punctuation = strdup(words[i]);
            for (int j = 0; j < strlen(word_without_punctuation); j++) {
                if (!isalpha(word_without_punctuation[j])) {
                    word_without_punctuation[j] = '\0';
                }
            }

            // Check if the word is in the dictionary
            if (!is_in_dictionary(word_without_punctuation)) {
                printf("The word '%s' is not in the dictionary.\n", words[i]);
            }

            free(word_without_punctuation);
        }
    }

    fclose(fp);
}

int main() {
    // Load the dictionary
    load_dictionary("dictionary.txt");

    // Spell check the document
    spell_check("document.txt");

    return 0;
}