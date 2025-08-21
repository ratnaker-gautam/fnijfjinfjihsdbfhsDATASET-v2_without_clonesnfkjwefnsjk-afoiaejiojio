//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000

typedef struct {
    char *word;
    int count;
} WordCount;

int compare_word_counts(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return wc2->count - wc1->count;
}

int main() {
    // Initialize the word count array.
    WordCount word_counts[MAX_WORDS];
    for (int i = 0; i < MAX_WORDS; i++) {
        word_counts[i].word = NULL;
        word_counts[i].count = 0;
    }

    // Get the input text.
    char input[10000];
    printf("Enter your text:\n");
    fgets(input, sizeof(input), stdin);

    // Tokenize the input text.
    char *token = strtok(input, " ");
    while (token != NULL) {
        // Find the word in the word count array.
        int index = -1;
        for (int i = 0; i < MAX_WORDS; i++) {
            if (word_counts[i].word != NULL && strcmp(word_counts[i].word, token) == 0) {
                index = i;
                break;
            }
        }

        // If the word was not found, add it to the array.
        if (index == -1) {
            index = 0;
            while (word_counts[index].word != NULL) {
                index++;
            }
            word_counts[index].word = strdup(token);
            word_counts[index].count = 0;
        }

        // Increment the count for the word.
        word_counts[index].count++;

        // Get the next token.
        token = strtok(NULL, " ");
    }

    // Sort the word count array by count.
    qsort(word_counts, MAX_WORDS, sizeof(WordCount), compare_word_counts);

    // Print the word count array.
    printf("\nWord frequencies:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word != NULL) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    // Free the memory allocated for the word count array.
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word != NULL) {
            free(word_counts[i].word);
        }
    }

    return 0;
}