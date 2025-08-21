//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *word;
    int score;
} SentimentWord;

SentimentWord sentiments[NUM_SENTIMENTS] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1},
    {"excited", 1},
    {"bored", -1},
    {"confused", 0}
};

int get_sentiment_score(char *sentence) {
    int score = 0;
    char *token;
    int i;

    token = strtok(sentence, " ");
    while (token!= NULL) {
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(token, sentiments[i].word) == 0) {
                score += sentiments[i].score;
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    return score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int sentiment_score;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    sentiment_score = get_sentiment_score(sentence);

    if (sentiment_score > 0) {
        printf("The sentiment is positive.\n");
    } else if (sentiment_score < 0) {
        printf("The sentiment is negative.\n");
    } else {
        printf("The sentiment is neutral.\n");
    }

    return 0;
}