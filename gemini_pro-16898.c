//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Structure to store a word and its frequency
typedef struct WordFrequency {
    char *word;
    int frequency;
} WordFrequency;

// Compare two WordFrequency structures by frequency
int compareWordFrequency(const void *a, const void *b) {
    const WordFrequency *wa = (const WordFrequency *)a;
    const WordFrequency *wb = (const WordFrequency *)b;
    return wb->frequency - wa->frequency;
}

// Main function
int main() {
    // Read input from standard input
    char *input = NULL;
    size_t input_size = 0;
    getline(&input, &input_size, stdin);

    // Tokenize the input into words
    char *token = strtok(input, " ");
    int num_words = 0;
    while (token != NULL) {
        num_words++;
        token = strtok(NULL, " ");
    }

    // Allocate memory for the WordFrequency array
    WordFrequency *word_frequencies = malloc(num_words * sizeof(WordFrequency));

    // Initialize the WordFrequency array
    token = strtok(input, " ");
    int index = 0;
    while (token != NULL) {
        word_frequencies[index].word = strdup(token);
        word_frequencies[index].frequency = 1;
        index++;
        token = strtok(NULL, " ");
    }

    // Count the frequency of each word
    for (int i = 0; i < num_words; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (strcmp(word_frequencies[i].word, word_frequencies[j].word) == 0) {
                word_frequencies[i].frequency++;
                word_frequencies[j].word = NULL;
            }
        }
    }

    // Sort the WordFrequency array by frequency
    qsort(word_frequencies, num_words, sizeof(WordFrequency), compareWordFrequency);

    // Print the WordFrequency array
    for (int i = 0; i < num_words; i++) {
        if (word_frequencies[i].word != NULL) {
            printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
        }
    }

    // Free the memory allocated for the WordFrequency array
    for (int i = 0; i < num_words; i++) {
        if (word_frequencies[i].word != NULL) {
            free(word_frequencies[i].word);
        }
    }
    free(word_frequencies);

    // Free the memory allocated for the input
    free(input);

    return 0;
}