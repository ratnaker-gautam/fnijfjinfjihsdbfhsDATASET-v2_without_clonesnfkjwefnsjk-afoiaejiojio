//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: systematic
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
    {"Joy", 1},
    {"Sadness", -1},
    {"Anger", -1}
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

    int sentiment_index = get_sentiment_index("Positive");
    int score = 0;

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int word_length = strlen(token);
        if (word_length > 0 && isalpha(token[0])) {
            int word_score = 0;
            if (strcmp(token, "happy") == 0) {
                word_score = 1;
            } else if (strcmp(token, "sad") == 0) {
                word_score = -1;
            } else if (strcmp(token, "angry") == 0) {
                word_score = -1;
            }

            score += word_score;
        }
        token = strtok(NULL, " ");
    }

    if (score > 0) {
        sentiment_index = get_sentiment_index("Positive");
    } else if (score < 0) {
        sentiment_index = get_sentiment_index("Negative");
    }

    return sentiment_index;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment_index = analyze_sentiment(sentence);

    if (sentiment_index == -1) {
        printf("Invalid sentence length.\n");
    } else {
        printf("Sentiment: %s\n", sentiments[sentiment_index].name);
    }

    return 0;
}