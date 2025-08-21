//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: light-weight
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
    int sentiment_index;
    int total_sentiment = 0;
    int word_count = 0;

    sentiment_index = get_sentiment_index("Positive");
    if (sentiment_index >= 0) {
        total_sentiment += sentiments[sentiment_index].value;
    }

    sentiment_index = get_sentiment_index("Negative");
    if (sentiment_index >= 0) {
        total_sentiment -= sentiments[sentiment_index].value;
    }

    sentiment_index = get_sentiment_index("Neutral");
    if (sentiment_index >= 0) {
        total_sentiment += sentiments[sentiment_index].value;
    }

    int i = 0;
    while (i < strlen(sentence)) {
        if (isalpha(sentence[i])) {
            char word[MAX_SENTENCE_LENGTH];
            int j = 0;
            while (isalpha(sentence[i]) && j < MAX_SENTENCE_LENGTH) {
                word[j] = tolower(sentence[i]);
                i++;
                j++;
            }
            word[j] = '\0';

            sentiment_index = get_sentiment_index(word);
            if (sentiment_index >= 0) {
                total_sentiment += sentiments[sentiment_index].value;
            }
        }
        i++;
        word_count++;
    }

    if (word_count == 0) {
        total_sentiment = 0;
    }

    return total_sentiment;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment_score = analyze_sentiment(sentence);

    printf("Sentiment score: %d\n", sentiment_score);

    return 0;
}