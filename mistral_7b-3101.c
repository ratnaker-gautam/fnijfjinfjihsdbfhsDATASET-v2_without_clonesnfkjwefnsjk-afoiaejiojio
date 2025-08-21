//MISTRAL-7B DATASET v1.0 Category: Text Summarizer ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int freq;
} Word;

void processText(char *text) {
    char *token = strtok(text, " .,!?:;()\"'");
    Word words[MAX_WORDS];
    int numWords = 0;

    while (token != NULL) {
        for (int i = 0; i < numWords; i++) {
            if (strcasecmp(token, words[i].word) == 0) {
                words[i].freq++;
                goto nextToken;
            }
        }

        if (numWords >= MAX_WORDS) {
            printf("Error: Too many unique words\n");
            exit(1);
        }

        strcpy(words[numWords].word, token);
        words[numWords++].freq = 1;

nextToken:
        token = strtok(NULL, " .,!?:;()\"'");
    }

    printf("Total words: %d\n", numWords);

    // Print top 10 most frequent words
    printf("Top 10 most frequent words:\n");
    for (int i = 0; i < 10 && i < numWords; i++) {
        printf("%d. %s: %d\n", i + 1, words[i].word, words[i].freq);
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog. The lazy dog barks at the quick brown fox.";

    processText(text);

    return 0;
}