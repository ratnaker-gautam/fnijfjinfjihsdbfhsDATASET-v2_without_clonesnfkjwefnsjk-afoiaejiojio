//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define NUM_SENTIMENTS 6

typedef struct {
    char *sentiment;
    int value;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1},
    {"excited", 1},
    {"bored", -1},
    {"neutral", 0}
};

int get_sentiment_index(char *sentiment) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiments[i].sentiment, sentiment) == 0) {
            return i;
        }
    }
    return -1;
}

int analyze_sentiment(char *sentence) {
    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        return -1;
    }

    int sentiment_index = get_sentiment_index(sentence);
    if (sentiment_index == -1) {
        return 0;
    }

    return sentiments[sentiment_index].value;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment = analyze_sentiment(sentence);

    if (sentiment == -1) {
        printf("Invalid sentence.\n");
    } else if (sentiment == 0) {
        printf("Neutral sentiment.\n");
    } else {
        printf("Sentiment: %s (%d)\n", sentiments[get_sentiment_index(sentence)].sentiment, sentiment);
    }

    return 0;
}