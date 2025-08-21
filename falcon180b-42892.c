//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *sentiment;
    int score;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1},
    {"excited", 1},
    {"bored", -1},
    {"neutral", 0}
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
    int total_score = 0;
    char *word;
    int i, j;

    word = strtok(sentence, " ");
    while (word!= NULL) {
        i = get_sentiment_index(word);
        if (i!= -1) {
            total_score += sentiments[i].score;
        }
        word = strtok(NULL, " ");
    }

    return total_score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment_score = analyze_sentiment(sentence);

    switch (sentiment_score) {
        case -6:
            printf("The sentiment is extremely negative.\n");
            break;
        case -5:
            printf("The sentiment is very negative.\n");
            break;
        case -4:
            printf("The sentiment is somewhat negative.\n");
            break;
        case -3:
            printf("The sentiment is slightly negative.\n");
            break;
        case -2:
            printf("The sentiment is somewhat positive.\n");
            break;
        case -1:
            printf("The sentiment is slightly positive.\n");
            break;
        case 0:
            printf("The sentiment is neutral.\n");
            break;
        case 1:
            printf("The sentiment is somewhat positive.\n");
            break;
        case 2:
            printf("The sentiment is very positive.\n");
            break;
        case 3:
            printf("The sentiment is extremely positive.\n");
            break;
        default:
            printf("The sentiment cannot be determined.\n");
            break;
    }

    return 0;
}