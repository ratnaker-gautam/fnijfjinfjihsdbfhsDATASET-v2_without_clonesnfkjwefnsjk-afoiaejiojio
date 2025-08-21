//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct {
    char *word;
    int count;
} word_count;

int compare_word_counts(const void *a, const void *b) {
    return ((word_count *)a)->count - ((word_count *)b)->count;
}

int main() {
    // Initialize the word counts.
    word_count word_counts[MAX_WORDS];
    for (int i = 0; i < MAX_WORDS; i++) {
        word_counts[i].word = NULL;
        word_counts[i].count = 0;
    }

    // Read the text from the user.
    char text[10000];
    printf("Enter your text: ");
    fgets(text, sizeof(text), stdin);

    // Tokenize the text.
    char *tokens = strtok(text, " ");
    while (tokens != NULL) {
        // Find the word in the word counts array.
        int index = -1;
        for (int i = 0; i < MAX_WORDS; i++) {
            if (word_counts[i].word != NULL && strcmp(word_counts[i].word, tokens) == 0) {
                index = i;
                break;
            }
        }

        // If the word is not found, add it to the array.
        if (index == -1) {
            for (int i = 0; i < MAX_WORDS; i++) {
                if (word_counts[i].word == NULL) {
                    word_counts[i].word = strdup(tokens);
                    word_counts[i].count = 1;
                    break;
                }
            }
        } else {
            // If the word is found, increment its count.
            word_counts[index].count++;
        }

        tokens = strtok(NULL, " ");
    }

    // Sort the word counts in descending order.
    qsort(word_counts, MAX_WORDS, sizeof(word_count), compare_word_counts);

    // Print the top 10 words.
    printf("The top 10 words are:\n");
    for (int i = 0; i < 10; i++) {
        if (word_counts[i].word != NULL) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    // Free the memory allocated for the word counts.
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word != NULL) {
            free(word_counts[i].word);
        }
    }

    return 0;
}