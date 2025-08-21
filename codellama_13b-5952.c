//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: systematic
/*
 * Word Frequency Counter in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

int main() {
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    int word_frequency[MAX_WORD_LENGTH];
    int i, j;

    // Initialize the word frequency array
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        word_frequency[i] = 0;
    }

    // Read lines from the standard input
    while (fgets(line, sizeof(line), stdin)) {
        // Split the line into words
        char *token = strtok(line, " ");
        while (token != NULL) {
            // Check if the word is already in the word frequency array
            for (i = 0; i < word_count; i++) {
                if (strcmp(token, word[i]) == 0) {
                    word_frequency[i]++;
                    break;
                }
            }

            // If the word is not in the array, add it to the end of the array
            if (i == word_count) {
                strcpy(word[word_count], token);
                word_frequency[word_count] = 1;
                word_count++;
            }

            // Get the next word
            token = strtok(NULL, " ");
        }
    }

    // Print the word frequency array
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", word[i], word_frequency[i]);
    }

    return 0;
}