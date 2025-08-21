//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: complete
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
    {"Positive", 1},
    {"Negative", -1},
    {"Neutral", 0},
    {"Happy", 1},
    {"Sad", -1},
    {"Angry", -1}
};

int get_sentiment_index(char *sentiment_name) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiment_name, sentiments[i].name) == 0) {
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

    int sentiment_index = -1;
    int score = 0;

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int token_index = get_sentiment_index(token);
        if (token_index!= -1) {
            score += sentiments[token_index].value;
            sentiment_index = token_index;
        }
        token = strtok(NULL, " ");
    }

    return sentiment_index;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence to analyze its sentiment:\n");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment_index = analyze_sentiment(sentence);

    if (sentiment_index == -1) {
        printf("Error: Sentence is too long or contains invalid words.\n");
    } else {
        printf("The sentiment of the sentence is: %s\n", sentiments[sentiment_index].name);
    }

    return 0;
}