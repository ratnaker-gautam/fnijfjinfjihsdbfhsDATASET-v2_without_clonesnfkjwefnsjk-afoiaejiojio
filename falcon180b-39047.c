//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *name;
    int weight;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1},
    {"excited", 1},
    {"bored", -1},
    {"confused", 0}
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

int analyze_sentence(char *sentence) {
    int total_sentiment = 0;
    int word_count = 0;
    char *word;
    int i;

    word = strtok(sentence, " ");
    while (word!= NULL) {
        i = get_sentiment_index(word);
        if (i!= -1) {
            total_sentiment += sentiments[i].weight;
        }
        word_count++;
        word = strtok(NULL, " ");
    }

    if (word_count > 0) {
        return total_sentiment / word_count;
    } else {
        return 0;
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int sentiment_score;

    printf("Enter a sentence to analyze: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    sentiment_score = analyze_sentence(sentence);

    if (sentiment_score > 0) {
        printf("The sentence is positive.\n");
    } else if (sentiment_score < 0) {
        printf("The sentence is negative.\n");
    } else {
        printf("The sentence is neutral.\n");
    }

    return 0;
}