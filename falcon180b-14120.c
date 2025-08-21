//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *keyword;
    int sentiment;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1},
    {"excited", 1},
    {"bored", -1},
    {"surprised", 1}
};

int get_sentiment(char *sentence) {
    int sentiment_score = 0;
    int i;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strstr(sentence, sentiments[i].keyword)) {
            sentiment_score += sentiments[i].sentiment;
        }
    }

    if (sentiment_score == 0) {
        return 0;
    } else if (sentiment_score > 0) {
        return 1;
    } else {
        return -1;
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int sentiment;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    sentiment = get_sentiment(sentence);

    if (sentiment == 1) {
        printf("The sentiment of the sentence is positive.\n");
    } else if (sentiment == -1) {
        printf("The sentiment of the sentence is negative.\n");
    } else {
        printf("The sentiment of the sentence is neutral.\n");
    }

    return 0;
}