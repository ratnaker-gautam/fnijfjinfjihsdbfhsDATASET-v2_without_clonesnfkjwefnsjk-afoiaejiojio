//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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
    {"Disgust", -1},
    {"Surprise", 1}
};

int get_sentiment_index(char *sentiment_name) {
    for (int i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiment_name, sentiments[i].name) == 0) {
            return i;
        }
    }
    return -1; // Sentiment not found
}

int analyze_sentence(char *sentence) {
    int sentiment_score = 0;
    int word_count = 0;

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int sentiment_index = get_sentiment_index(token);
        if (sentiment_index!= -1) {
            sentiment_score += sentiments[sentiment_index].value;
            word_count++;
        }
        token = strtok(NULL, " ");
    }

    if (word_count > 0) {
        return sentiment_score / word_count;
    } else {
        return 0;
    }
}

int main() {
    char input_text[MAX_SENTENCE_LEN];

    printf("Enter a sentence to analyze: ");
    fgets(input_text, MAX_SENTENCE_LEN, stdin);

    int sentiment_score = analyze_sentence(input_text);

    if (sentiment_score > 0) {
        printf("The sentiment of the sentence is positive.\n");
    } else if (sentiment_score < 0) {
        printf("The sentiment of the sentence is negative.\n");
    } else {
        printf("The sentiment of the sentence is neutral.\n");
    }

    return 0;
}