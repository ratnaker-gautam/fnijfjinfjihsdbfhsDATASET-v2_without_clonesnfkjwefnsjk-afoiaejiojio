//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 20
#define NUM_SENTIMENTS 3

struct sentiment {
    char *name;
    int value;
};

struct sentiment sentiments[NUM_SENTIMENTS] = {
    {"positive", 1},
    {"negative", -1},
    {"neutral", 0}
};

int get_sentiment_index(char *sentiment_name) {
    for (int i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiment_name, sentiments[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

int analyze_sentiment(char *sentence) {
    int total_sentiment = 0;
    int num_words = 0;
    char *word;

    word = strtok(sentence, " ");
    while (word!= NULL) {
        int word_sentiment = get_sentiment_index(word);
        if (word_sentiment!= -1) {
            total_sentiment += word_sentiment;
            num_words++;
        }
        word = strtok(NULL, " ");
    }

    if (num_words == 0) {
        return 0;
    }

    return total_sentiment / num_words;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment_value = analyze_sentiment(sentence);

    switch (sentiment_value) {
        case 1:
            printf("The sentiment is positive.\n");
            break;
        case -1:
            printf("The sentiment is negative.\n");
            break;
        default:
            printf("The sentiment is neutral.\n");
            break;
    }

    return 0;
}