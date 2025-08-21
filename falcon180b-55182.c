//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: minimalist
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
    {"joy", 1},
    {"sadness", -1},
    {"anger", -1},
    {"fear", -1},
    {"disgust", -1},
    {"surprise", 1}
};

int get_sentiment_value(char *sentiment_name) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiments[i].name, sentiment_name) == 0) {
            return sentiments[i].value;
        }
    }
    return 0;
}

int analyze_sentiment(char *sentence) {
    int total_sentiment_value = 0;
    char *word;
    int word_length;
    int i;

    word = strtok(sentence, " ");
    while (word!= NULL) {
        word_length = strlen(word);
        for (i = 0; i < word_length; i++) {
            if (isalpha(word[i])) {
                word[i] = tolower(word[i]);
            }
        }
        total_sentiment_value += get_sentiment_value(word);
        word = strtok(NULL, " ");
    }

    return total_sentiment_value;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment_value = analyze_sentiment(sentence);

    if (sentiment_value > 0) {
        printf("The sentiment is positive.\n");
    } else if (sentiment_value < 0) {
        printf("The sentiment is negative.\n");
    } else {
        printf("The sentiment is neutral.\n");
    }

    return 0;
}