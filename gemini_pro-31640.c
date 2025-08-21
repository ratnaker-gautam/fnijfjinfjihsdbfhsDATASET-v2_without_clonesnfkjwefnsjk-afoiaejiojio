//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} word_count_t;

int compare_word_counts(const void *a, const void *b) {
    const word_count_t *word_count_a = (const word_count_t *)a;
    const word_count_t *word_count_b = (const word_count_t *)b;

    return strcmp(word_count_a->word, word_count_b->word);
}

int main() {
    char *text = "This is a sample text to demonstrate the word frequency counter.";
    char *words[MAX_WORDS];
    int word_counts[MAX_WORDS];
    int num_words = 0;

    // Tokenize the text into words.
    char *token = strtok(text, " ");
    while (token != NULL) {
        words[num_words] = token;
        word_counts[num_words] = 1;
        num_words++;
        token = strtok(NULL, " ");
    }

    // Count the frequency of each word.
    for (int i = 0; i < num_words; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                word_counts[i]++;
                words[j] = NULL;
            }
        }
    }

    // Sort the words by frequency.
    qsort(words, num_words, sizeof(char *), compare_word_counts);

    // Print the word frequencies.
    for (int i = 0; i < num_words; i++) {
        if (words[i] != NULL) {
            printf("%s: %d\n", words[i], word_counts[i]);
        }
    }

    return 0;
}