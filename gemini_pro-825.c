//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    return strcmp(((Word *)a)->word, ((Word *)b)->word);
}

int main() {
    // Get the input text.
    char *text = NULL;
    size_t len = 0;
    getline(&text, &len, stdin);

    // Tokenize the input text into words.
    char *token = strtok(text, " ");
    Word words[MAX_WORDS];
    int wordCount = 0;
    while (token != NULL) {
        // Check if the word is already in the list.
        int found = 0;
        for (int i = 0; i < wordCount; i++) {
            if (strcmp(words[i].word, token) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        // If the word is not in the list, add it.
        if (!found) {
            strcpy(words[wordCount].word, token);
            words[wordCount].count = 1;
            wordCount++;
        }

        // Get the next token.
        token = strtok(NULL, " ");
    }

    // Sort the words by frequency.
    qsort(words, wordCount, sizeof(Word), compareWords);

    // Print the word frequencies.
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Free the allocated memory.
    free(text);

    return 0;
}