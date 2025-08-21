//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWordCount(const void *a, const void *b) {
    WordCount *wa = (WordCount *) a;
    WordCount *wb = (WordCount *) b;
    return strcmp(wa->word, wb->word);
}

int main() {
    char *text = "The quick brown fox jumped over the lazy dog. The quick brown fox jumped over the lazy dog. The quick brown fox jumped over the lazy dog.";
    char *token;
    int wordCount = 0;
    WordCount *words = NULL;

    // Tokenize the text
    token = strtok(text, " ");
    while (token != NULL) {
        wordCount++;
        token = strtok(NULL, " ");
    }

    // Allocate memory for the words array
    words = malloc(sizeof(WordCount) * wordCount);

    // Tokenize the text again and count the words
    token = strtok(text, " ");
    int i = 0;
    while (token != NULL) {
        words[i].word = malloc(strlen(token) + 1);
        strcpy(words[i].word, token);
        words[i].count = 1;

        token = strtok(NULL, " ");
        i++;
    }

    // Sort the words array
    qsort(words, wordCount, sizeof(WordCount), compareWordCount);

    // Count the occurrences of each word
    for (i = 0; i < wordCount; i++) {
        for (int j = i + 1; j < wordCount; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[i].count++;
                words[j].word = NULL;
            }
        }
    }

    // Print the word counts
    printf("Word Count:\n");
    for (i = 0; i < wordCount; i++) {
        if (words[i].word != NULL) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    // Free the memory allocated for the words array
    for (i = 0; i < wordCount; i++) {
        free(words[i].word);
    }
    free(words);

    return 0;
}