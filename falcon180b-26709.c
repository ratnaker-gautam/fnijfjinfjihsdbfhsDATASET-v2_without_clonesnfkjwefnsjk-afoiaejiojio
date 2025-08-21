//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *sentiment;
    double weight;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"happy", 1.0},
    {"sad", -1.0},
    {"angry", -1.0},
    {"excited", 1.0},
    {"bored", -1.0},
    {"neutral", 0.0}
};

double get_sentiment_score(char *sentence) {
    double score = 0.0;
    int i;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        char *word = strtok(sentence, " ");
        while (word!= NULL) {
            if (strcmp(word, sentiments[i].sentiment) == 0) {
                score += sentiments[i].weight;
            }
            word = strtok(NULL, " ");
        }
    }

    return score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence to analyze:\n");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    double sentiment_score = get_sentiment_score(sentence);

    if (sentiment_score > 0.0) {
        printf("The sentiment is positive.\n");
    } else if (sentiment_score < 0.0) {
        printf("The sentiment is negative.\n");
    } else {
        printf("The sentiment is neutral.\n");
    }

    return 0;
}