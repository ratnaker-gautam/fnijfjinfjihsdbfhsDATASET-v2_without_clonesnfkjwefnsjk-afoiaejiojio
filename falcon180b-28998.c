//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 4

typedef struct {
    char *name;
    int value;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"Positive", 1},
    {"Negative", -1},
    {"Neutral", 0},
    {"Mixed", 0}
};

int get_sentiment_index(char *sentiment_name) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiments[i].name, sentiment_name) == 0) {
            return i;
        }
    }
    return -1;
}

int count_words(char *sentence) {
    int count = 0;
    char *token;
    token = strtok(sentence, " ");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

int analyze_sentiment(char *sentence) {
    int sentiment_index;
    int word_count = count_words(sentence);
    char *token;
    int total_sentiment = 0;

    token = strtok(sentence, " ");
    while (token!= NULL) {
        sentiment_index = get_sentiment_index(token);
        if (sentiment_index!= -1) {
            total_sentiment += sentiments[sentiment_index].value;
        }
        token = strtok(NULL, " ");
    }

    if (word_count == 0) {
        return 0;
    }

    return total_sentiment / word_count;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int sentiment_value;

    printf("Enter a sentence to analyze its sentiment:\n");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    sentiment_value = analyze_sentiment(sentence);

    switch (sentiment_value) {
        case 1:
            printf("The sentiment of the sentence is positive.\n");
            break;
        case -1:
            printf("The sentiment of the sentence is negative.\n");
            break;
        case 0:
            printf("The sentiment of the sentence is neutral.\n");
            break;
        default:
            printf("The sentiment of the sentence is mixed.\n");
            break;
    }

    return 0;
}