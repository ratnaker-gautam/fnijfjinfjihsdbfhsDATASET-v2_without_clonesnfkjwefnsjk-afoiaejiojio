//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_LEN 100

typedef struct {
    char *word;
    int count;
} word_t;

int compare(const void *a, const void *b) {
    return strcmp(((word_t *)a)->word, ((word_t *)b)->word);
}

int main() {
    // Initialize the word array
    word_t words[MAX_WORDS];
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word = NULL;
        words[i].count = 0;
    }

    // Read the input text
    char text[100000];
    printf("Enter your text (max 100,000 characters):\n");
    fgets(text, 100000, stdin);

    // Tokenize the text and count the words
    char *token = strtok(text, " ");
    int word_count = 0;
    while (token != NULL) {
        // Check if the word is already in the array
        int found = 0;
        for (int i = 0; i < word_count; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        // If the word is not in the array, add it
        if (!found) {
            words[word_count].word = strdup(token);
            words[word_count].count = 1;
            word_count++;
        }

        // Get the next token
        token = strtok(NULL, " ");
    }

    // Sort the words alphabetically
    qsort(words, word_count, sizeof(word_t), compare);

    // Print the word frequencies
    printf("\nWord frequencies:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Free the allocated memory
    for (int i = 0; i < word_count; i++) {
        free(words[i].word);
    }

    return 0;
}