//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: portable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>

#define MAX_SENTIMENT_WORDS 100

typedef struct SentimentWord {
    char *word;
    int sentiment;
} SentimentWord;

SentimentWord sentiment_words[MAX_SENTIMENT_WORDS];

void load_sentiment_words() {
    sentiment_words[0].word = "Excellent";
    sentiment_words[0].sentiment = 5;

    sentiment_words[1].word = "Good";
    sentiment_words[1].sentiment = 4;

    sentiment_words[2].word = "Average";
    sentiment_words[2].sentiment = 3;

    sentiment_words[3].word = "Bad";
    sentiment_words[3].sentiment = 2;

    sentiment_words[4].word = "Horrible";
    sentiment_words[4].sentiment = 1;
}

int sentiment_analysis(char *text) {
    int sentiment = 0;
    load_sentiment_words();

    for (int i = 0; i < MAX_SENTIMENT_WORDS; i++) {
        if (strstr(text, sentiment_words[i].word) != NULL) {
            sentiment += sentiment_words[i].sentiment;
        }
    }

    return sentiment;
}

int main() {
    char text[] = "This is an excellent piece of writing.";

    int sentiment = sentiment_analysis(text);

    printf("The sentiment of the text is: %d\n", sentiment);

    return 0;
}