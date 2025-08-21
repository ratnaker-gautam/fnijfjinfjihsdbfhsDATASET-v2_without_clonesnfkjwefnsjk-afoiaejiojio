//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 500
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
    {"confused", 0}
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

    int total_value = 0;
    int num_words = 0;
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int sentiment_index = get_sentiment_index(token);
        if (sentiment_index!= -1) {
            total_value += sentiments[sentiment_index].value;
            num_words++;
        }
        token = strtok(NULL, " ");
    }

    if (num_words == 0) {
        return 0;
    }

    return total_value / num_words;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment_value = analyze_sentiment(sentence);

    if (sentiment_value == -1) {
        printf("Sentence is too long.\n");
    } else if (sentiment_value == 0) {
        printf("Neutral sentence.\n");
    } else {
        printf("Sentiment: %s\n", sentiments[get_sentiment_index("happy")].sentiment);
    }

    return 0;
}