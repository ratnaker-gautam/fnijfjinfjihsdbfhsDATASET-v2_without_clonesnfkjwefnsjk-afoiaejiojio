//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char word[MAX_SENTENCE_LENGTH];
    int score;
} SentimentWord;

SentimentWord sentiments[NUM_SENTIMENTS] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1},
    {"excited", 1},
    {"bored", -1},
    {"confused", -1}
};

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int getSentimentScore(char *sentence) {
    int score = 0;
    char *word = strtok(sentence, " ");

    while (word!= NULL) {
        int i;
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(word, sentiments[i].word) == 0) {
                score += sentiments[i].score;
                break;
            }
        }

        word = strtok(NULL, " ");
    }

    return score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int score;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    sentence[strcspn(sentence, "\n")] = '\0';

    score = getSentimentScore(sentence);
    printf("Sentiment score: %d\n", score);

    return 0;
}