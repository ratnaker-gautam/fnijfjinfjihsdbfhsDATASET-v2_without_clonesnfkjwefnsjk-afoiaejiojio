//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

enum sentiment_t {
    NEGATIVE = -3,
    SLIGHTLY_NEGATIVE = -2,
    NEUTRAL = 0,
    SLIGHTLY_POSITIVE = 2,
    POSITIVE = 3
};

struct sentiment_score_t {
    char *sentiment_name;
    int score;
};

struct sentiment_score_t sentiment_scores[NUM_SENTIMENTS] = {
    {"negative", NEGATIVE},
    {"slightly negative", SLIGHTLY_NEGATIVE},
    {"neutral", NEUTRAL},
    {"slightly positive", SLIGHTLY_POSITIVE},
    {"positive", POSITIVE}
};

int get_sentiment_index(char *sentiment_name) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiment_name, sentiment_scores[i].sentiment_name) == 0) {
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

    int score = 0;
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int sentiment_index = get_sentiment_index(token);
        if (sentiment_index!= -1) {
            score += sentiment_scores[sentiment_index].score;
        }
        token = strtok(NULL, " ");
    }

    return score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence to analyze its sentiment:\n");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment_score = analyze_sentiment(sentence);

    if (sentiment_score == -1) {
        printf("Error: Sentence is too long.\n");
    } else {
        printf("Sentiment score: %d\n", sentiment_score);
    }

    return 0;
}