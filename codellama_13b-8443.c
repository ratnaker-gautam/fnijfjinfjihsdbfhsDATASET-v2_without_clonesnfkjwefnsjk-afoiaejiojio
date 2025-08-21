//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: ephemeral
/*
 * Unique C Word Frequency Counter
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 32
#define MAX_LINE_LENGTH 256

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} word_t;

int main() {
    // Initialize variables
    word_t words[MAX_LINE_LENGTH];
    int i, j, n_words = 0;
    char line[MAX_LINE_LENGTH];

    // Read input
    while (fgets(line, MAX_LINE_LENGTH, stdin)) {
        // Convert to lowercase
        for (i = 0; line[i]; i++) {
            line[i] = tolower(line[i]);
        }

        // Split line into words
        char* word = strtok(line, " \t\n");
        while (word) {
            // Add word to array if it doesn't already exist
            int found = 0;
            for (i = 0; i < n_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                strcpy(words[n_words].word, word);
                words[n_words].frequency = 1;
                n_words++;
            } else {
                // Increment frequency of existing word
                words[i].frequency++;
            }

            // Get next word
            word = strtok(NULL, " \t\n");
        }
    }

    // Print results
    for (i = 0; i < n_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}