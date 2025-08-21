//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 1000

typedef struct {
    char *word;
    int frequency;
} word_t;

int main(void) {
    // Load the log file
    FILE *file = fopen("example.log", "r");
    assert(file != NULL);

    // Create an array to store the words and their frequencies
    word_t *words = calloc(MAX_WORDS, sizeof(word_t));
    assert(words != NULL);

    // Read the log file and count the occurrences of each word
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        // Tokenize the line into individual words
        char *token = strtok(line, " ");
        while (token != NULL && token[0] != '\0') {
            // Check if the word is not already in the array
            int i = 0;
            while (i < MAX_WORDS && words[i].word != NULL) {
                if (strcmp(words[i].word, token) == 0) {
                    // Increment the frequency of the word
                    words[i].frequency++;
                    break;
                }
                i++;
            }
            if (i == MAX_WORDS) {
                // If the word is not already in the array, add it
                word_t *new_word = calloc(1, sizeof(word_t));
                new_word->word = token;
                new_word->frequency = 1;
                words = realloc(words, (i + 1) * sizeof(word_t));
                words[i] = *new_word;
            }
            token = strtok(NULL, " ");
        }
    }

    // Print the summary of the most frequent words
    int max_frequency = 0;
    char *max_word = NULL;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency > max_frequency) {
            max_frequency = words[i].frequency;
            max_word = words[i].word;
        }
    }
    printf("Most frequent words in the log file:\n");
    printf("1. %s (%d)\n", max_word, max_frequency);
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency > 0) {
            printf("2. %s (%d)\n", words[i].word, words[i].frequency);
        }
    }

    // Free the memory allocated for the words
    free(words);

    return 0;
}