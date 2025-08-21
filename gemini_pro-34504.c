//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    return strcmp(((Word *)a)->word, ((Word *)b)->word);
}

int main() {
    // Get the input text
    char *text = NULL;
    size_t len = 0;
    getline(&text, &len, stdin);

    // Tokenize the text into words
    char *words[MAX_WORDS];
    int numWords = 0;
    char *token = strtok(text, " ");
    while (token != NULL && numWords < MAX_WORDS) {
        words[numWords++] = token;
        token = strtok(NULL, " ");
    }

    // Count the occurrences of each word
    Word wordCounts[MAX_WORDS];
    int numWordCounts = 0;
    for (int i = 0; i < numWords; i++) {
        // Convert the word to lowercase for case-insensitive comparison
        for (int j = 0; j < strlen(words[i]); j++) {
            words[i][j] = tolower(words[i][j]);
        }

        // Check if the word is already in the wordCounts array
        int found = 0;
        for (int j = 0; j < numWordCounts; j++) {
            if (strcmp(wordCounts[j].word, words[i]) == 0) {
                wordCounts[j].count++;
                found = 1;
                break;
            }
        }

        // If the word is not in the wordCounts array, add it
        if (!found) {
            strcpy(wordCounts[numWordCounts].word, words[i]);
            wordCounts[numWordCounts].count = 1;
            numWordCounts++;
        }
    }

    // Sort the wordCounts array by word
    qsort(wordCounts, numWordCounts, sizeof(Word), compareWords);

    // Print the summary
    printf("Summary:\n");
    for (int i = 0; i < numWordCounts; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    // Free the allocated memory
    free(text);
    for (int i = 0; i < numWords; i++) {
        free(words[i]);
    }

    return 0;
}