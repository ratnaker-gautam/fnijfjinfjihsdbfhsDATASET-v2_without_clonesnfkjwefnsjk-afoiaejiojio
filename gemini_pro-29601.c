//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct word {
    char *word;
    int count;
} word;

int compare(const void *a, const void *b) {
    return strcmp(((word *)a)->word, ((word *)b)->word);
}

int main() {
    // Initialize the word array.
    word *words = malloc(sizeof(word) * 1000);
    int wordCount = 0;

    // Read the input.
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    while ((read = getline(&line, &len, stdin)) != -1) {
        // Tokenize the line.
        char *token = strtok(line, " ");
        while (token != NULL) {
            // Check if the word is already in the array.
            int i;
            for (i = 0; i < wordCount; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }

            // If the word is not in the array, add it.
            if (i == wordCount) {
                words[wordCount].word = malloc(strlen(token) + 1);
                strcpy(words[wordCount].word, token);
                words[wordCount].count = 1;
                wordCount++;
            }

            // Get the next token.
            token = strtok(NULL, " ");
        }
    }

    // Sort the words.
    qsort(words, wordCount, sizeof(word), compare);

    // Print the words and their counts.
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Free the memory.
    for (int i = 0; i < wordCount; i++) {
        free(words[i].word);
    }
    free(words);
    free(line);

    return 0;
}