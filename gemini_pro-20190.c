//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordFrequency;

int compare_word_frequencies(const void *a, const void *b) {
    const WordFrequency *wa = (const WordFrequency *)a;
    const WordFrequency *wb = (const WordFrequency *)b;
    return wb->count - wa->count;
}

int main() {
    // Create an array of word frequencies
    WordFrequency word_frequencies[MAX_WORDS];
    int num_words = 0;

    // Read the input text
    char *text = NULL;
    size_t text_length = 0;
    getline(&text, &text_length, stdin);

    // Tokenize the input text
    char *token = strtok(text, " ");
    while (token != NULL) {
        // Find the word frequency for the current token
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, word_frequencies[i].word) == 0) {
                word_frequencies[i].count++;
                break;
            }
        }

        // If the word frequency was not found, add a new entry
        if (i == num_words) {
            word_frequencies[num_words].word = malloc(strlen(token) + 1);
            strcpy(word_frequencies[num_words].word, token);
            word_frequencies[num_words].count = 1;
            num_words++;
        }

        // Get the next token
        token = strtok(NULL, " ");
    }

    // Sort the word frequencies in descending order
    qsort(word_frequencies, num_words, sizeof(WordFrequency), compare_word_frequencies);

    // Print the top 10 most frequent words
    int i;
    for (i = 0; i < 10 && i < num_words; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].count);
    }

    // Free the allocated memory
    for (i = 0; i < num_words; i++) {
        free(word_frequencies[i].word);
    }
    free(text);

    return 0;
}