//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTIMENT_WORDS 20

typedef struct SentimentWord {
    char word[20];
    int positive_sentiment;
    int negative_sentiment;
} SentimentWord;

SentimentWord sentiment_words[MAX_SENTIMENT_WORDS] = {
    {"happy", 5, 0},
    {"sad", -3, 0},
    {"joy", 4, 0},
    {"anger", -2, 0},
    {"love", 3, 0},
    {"hate", -4, 0},
    {"fear", -1, 0},
    {"optimism", 2, 0},
    {"pessimism", -2, 0},
    {"doubt", -1, 0},
    {"confidence", 2, 0},
    {"strength", 4, 0},
    {"weakness", -3, 0},
    {"inspiration", 3, 0},
    {"motivation", 2, 0},
    {"sadness", -2, 0},
    {"frustration", -2, 0},
    {"annoyance", -1, 0},
    {"satisfaction", 4, 0},
    {"contentment", 3, 0}
};

int main() {
    char text[1000];
    printf("Enter text: ");
    fgets(text, 1000, stdin);

    int sentiment_score = 0;
    for (int i = 0; i < MAX_SENTIMENT_WORDS; i++) {
        if (strstr(text, sentiment_words[i].word)) {
            sentiment_score += sentiment_words[i].positive_sentiment - sentiment_words[i].negative_sentiment;
        }
    }

    printf("Sentiment score: %d\n", sentiment_score);

    return 0;
}