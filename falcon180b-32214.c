//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define MAX_SENTENCE_LEN 1000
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
    {"Surprise", 1},
    {"Disgust", -1}
};

char *tokenize(char *sentence) {
    char *token = strtok(sentence, ",.?!;:");
    while (token!= NULL) {
        printf("%s ", token);
        token = strtok(NULL, ",.?!;:");
    }
    printf("\n");
}

int get_sentiment_score(char *sentence) {
    int score = 0;
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        int sentiment_count = 0;
        char *word = strtok(sentence, ",.?!;:");
        while (word!= NULL) {
            if (strcmp(word, sentiments[i].name) == 0) {
                sentiment_count++;
            }
            word = strtok(NULL, ",.?!;:");
        }
        if (sentiment_count > 0) {
            score += sentiments[i].value * sentiment_count;
        }
    }
    return score;
}

int main() {
    char sentence[MAX_SENTENCE_LEN];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LEN, stdin);
    int sentiment_score = get_sentiment_score(sentence);
    if (sentiment_score > 0) {
        printf("The sentence expresses a positive sentiment.\n");
    } else if (sentiment_score < 0) {
        printf("The sentence expresses a negative sentiment.\n");
    } else {
        printf("The sentence is neutral.\n");
    }
    return 0;
}