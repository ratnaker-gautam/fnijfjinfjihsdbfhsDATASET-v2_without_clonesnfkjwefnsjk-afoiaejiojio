//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *keyword;
    int score;
} SentimentKeyword;

SentimentKeyword keywords[] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1},
    {"excited", 1},
    {"disappointed", -1},
    {"surprised", 1}
};

void preprocess(char *sentence) {
    int i, j;
    char *token;

    // Convert to lowercase
    for (i = 0; sentence[i]!= '\0'; i++) {
        sentence[i] = tolower(sentence[i]);
    }

    // Remove punctuations
    for (i = 0, j = 0; sentence[i]!= '\0'; i++) {
        if (!isalnum(sentence[i])) {
            continue;
        }
        sentence[j++] = sentence[i];
    }
    sentence[j] = '\0';
}

int get_sentiment_score(char *sentence) {
    int i, score = 0;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strstr(sentence, keywords[i].keyword)) {
            score += keywords[i].score;
        }
    }

    return score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    preprocess(sentence);
    int score = get_sentiment_score(sentence);

    if (score > 0) {
        printf("The sentiment is positive.\n");
    } else if (score < 0) {
        printf("The sentiment is negative.\n");
    } else {
        printf("The sentiment is neutral.\n");
    }

    return 0;
}