//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: peaceful
// Word Frequency Counter Example Program

#include <stdio.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORD_COUNT 100

int main() {
    // Declare variables
    char input[MAX_WORD_COUNT][MAX_WORD_LENGTH];
    int word_count = 0;
    int word_frequencies[MAX_WORD_COUNT];
    char current_word[MAX_WORD_LENGTH];
    int current_word_length;
    int i, j;

    // Initialize variables
    for (i = 0; i < MAX_WORD_COUNT; i++) {
        word_frequencies[i] = 0;
    }

    // Read input from user
    while (word_count < MAX_WORD_COUNT) {
        scanf("%s", current_word);
        current_word_length = strlen(current_word);

        // Check if word is already in list
        for (i = 0; i < word_count; i++) {
            if (strcmp(current_word, input[i]) == 0) {
                // Word is already in list, increase frequency
                word_frequencies[i]++;
                break;
            }
        }

        // Word is not in list, add it
        if (i == word_count) {
            strcpy(input[word_count], current_word);
            word_frequencies[word_count]++;
            word_count++;
        }
    }

    // Print word frequencies
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", input[i], word_frequencies[i]);
    }

    return 0;
}