//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *word;
    int count;
} word_t;

int compare_words(const void *a, const void *b) {
    return strcmp(((word_t *)a)->word, ((word_t *)b)->word);
}

int main() {
    // Get the input text
    char *text = NULL;
    size_t len = 0;
    getline(&text, &len, stdin);

    // Tokenize the text into words
    char *token = strtok(text, " ,.:;!?\n");
    word_t *words = NULL;
    int num_words = 0;
    while (token != NULL) {
        // Check if the word is already in the list
        int found = 0;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        // If the word is not in the list, add it
        if (!found) {
            words = realloc(words, (num_words + 1) * sizeof(word_t));
            words[num_words].word = strdup(token);
            words[num_words].count = 1;
            num_words++;
        }

        // Get the next token
        token = strtok(NULL, " ,.:;!?\n");
    }

    // Sort the words by frequency
    qsort(words, num_words, sizeof(word_t), compare_words);

    // Print the word frequencies
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Free the memory
    for (int i = 0; i < num_words; i++) {
        free(words[i].word);
    }
    free(words);
    free(text);

    return 0;
}