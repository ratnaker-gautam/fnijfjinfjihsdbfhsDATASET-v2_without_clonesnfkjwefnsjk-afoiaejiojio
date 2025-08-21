//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct word_count {
    char *word;
    int count;
};

// Function to compare two word_count structs by count
int word_count_cmp(const void *a, const void *b) {
    const struct word_count *wa = (const struct word_count *)a;
    const struct word_count *wb = (const struct word_count *)b;

    return wb->count - wa->count;
}

int main() {
    // Get the input text from the user
    char *text = NULL;
    size_t len = 0;
    printf("Enter your text:\n");
    getline(&text, &len, stdin);

    // Tokenize the input text into an array of words
    char *token = strtok(text, " ");
    struct word_count *word_counts = NULL;
    size_t word_count_size = 0;
    while (token != NULL) {
        // Check if the word is already in the word_counts array
        int found = 0;
        for (size_t i = 0; i < word_count_size; i++) {
            if (strcmp(word_counts[i].word, token) == 0) {
                word_counts[i].count++;
                found = 1;
                break;
            }
        }

        // If the word is not in the word_counts array, add it
        if (!found) {
            word_count_size++;
            word_counts = realloc(word_counts, word_count_size * sizeof(struct word_count));
            word_counts[word_count_size - 1].word = strdup(token);
            word_counts[word_count_size - 1].count = 1;
        }

        // Get the next token
        token = strtok(NULL, " ");
    }

    // Sort the word_counts array by count
    qsort(word_counts, word_count_size, sizeof(struct word_count), word_count_cmp);

    // Print the word_counts array
    printf("Word frequencies:\n");
    for (size_t i = 0; i < word_count_size; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    // Free the memory allocated for the input text and the word_counts array
    free(text);
    for (size_t i = 0; i < word_count_size; i++) {
        free(word_counts[i].word);
    }
    free(word_counts);

    return 0;
}