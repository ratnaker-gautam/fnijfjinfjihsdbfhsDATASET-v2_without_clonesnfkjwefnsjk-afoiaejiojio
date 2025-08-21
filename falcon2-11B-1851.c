//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LENGTH 1000

typedef struct {
    char* word;
    float score;
} Sentiment;

Sentiment sentiment_dict[MAX_LENGTH];
int sentiment_dict_size = 0;

void init_sentiment_dict(void) {
    sentiment_dict_size = 0;
}

void add_sentiment(const char* word, float score) {
    if (sentiment_dict_size >= MAX_LENGTH) {
        printf("Sentiment dictionary is full.\n");
        return;
    }

    Sentiment new_sentiment = {word, score};
    sentiment_dict[sentiment_dict_size++] = new_sentiment;
}

float get_sentiment_score(const char* word) {
    for (int i = 0; i < sentiment_dict_size; i++) {
        if (strcmp(sentiment_dict[i].word, word) == 0) {
            return sentiment_dict[i].score;
        }
    }
    return 0.0f;
}

int main(void) {
    init_sentiment_dict();

    add_sentiment("happy", 0.9f);
    add_sentiment("sad", 0.2f);
    add_sentiment("angry", 0.7f);
    add_sentiment("neutral", 0.5f);
    add_sentiment("funny", 0.8f);

    printf("Sentiment score for 'happy': %f\n", get_sentiment_score("happy"));
    printf("Sentiment score for'sad': %f\n", get_sentiment_score("sad"));
    printf("Sentiment score for 'angry': %f\n", get_sentiment_score("angry"));
    printf("Sentiment score for 'neutral': %f\n", get_sentiment_score("neutral"));
    printf("Sentiment score for 'funny': %f\n", get_sentiment_score("funny"));

    return 0;
}