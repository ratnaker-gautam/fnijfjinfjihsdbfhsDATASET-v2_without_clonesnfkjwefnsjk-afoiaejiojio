//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTIMENT_WORDS 20

typedef struct SentimentWord {
    char *word;
    int sentiment;
} SentimentWord;

SentimentWord words[MAX_SENTIMENT_WORDS] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1},
    {"joyful", 1},
    {"peaceful", 1},
    {"worried", -1},
    {"excited", 1},
    {"calm", 0},
    {"neutral", 0},
    {"frustrated", -1},
    {"proud", 1},
    {"ashamed", -1},
    {"fearful", -1},
    {"optimistic", 1},
    {"pessimistic", -1},
    {"hopeful", 1},
    {"desperate", -1},
    {"content", 0},
    {"fulfilled", 1},
    {"unsatisfied", -1}
};

int main() {
    char text[1000];
    int i, sentiment_score = 0;

    printf("Enter text: ");
    fgets(text, 1000, stdin);

    // Analyze text sentiment
    for (i = 0; i < MAX_SENTIMENT_WORDS; i++) {
        if (strstr(text, words[i].word) != NULL) {
            sentiment_score += words[i].sentiment;
        }
    }

    // Print sentiment score
    printf("Sentiment score: %d\n", sentiment_score);

    return 0;
}