//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *name;
    int value;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"Joy", 1},
    {"Sadness", -1},
    {"Anger", -1},
    {"Fear", -1},
    {"Disgust", -1},
    {"Surprise", 1}
};

int analyze_sentiment(char *sentence) {
    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        printf("Sentence too long.\n");
        return -1;
    }

    int score = 0;
    for (int i = 0; i < NUM_SENTIMENTS; i++) {
        int count = 0;
        char *word;
        while ((word = strtok(sentence, " "))!= NULL) {
            if (strcasecmp(word, sentiments[i].name) == 0) {
                count++;
            }
        }
        score += count * sentiments[i].value;
    }

    return score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence to analyze its sentiment:\n");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment_score = analyze_sentiment(sentence);

    if (sentiment_score == -1) {
        return 1;
    }

    printf("Sentiment score: %d\n", sentiment_score);

    return 0;
}