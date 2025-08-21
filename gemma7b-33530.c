//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SENTIMENT_WORDS 100

typedef struct SentimentWord {
    char word[MAX_SENTIMENT_WORDS];
    int sentiment;
} SentimentWord;

SentimentWord sentimentWords[MAX_SENTIMENT_WORDS];

void initializeSentimentWords() {
    int i = 0;
    for (i = 0; i < MAX_SENTIMENT_WORDS; i++) {
        sentimentWords[i].word[0] = '\0';
        sentimentWords[i].sentiment = 0;
    }
}

void addSentimentWord(char *word, int sentiment) {
    int i = 0;
    for (i = 0; sentimentWords[i].word[0] != '\0'; i++) {
        if (strcmp(word, sentimentWords[i].word) == 0) {
            sentimentWords[i].sentiment = sentiment;
            return;
        }
    }

    // If the word is not found, add it to the end of the list
    for (i = MAX_SENTIMENT_WORDS - 1; sentimentWords[i].word[0] != '\0'; i--) {
        if (sentimentWords[i].word[0] == '\0') {
            strcpy(sentimentWords[i].word, word);
            sentimentWords[i].sentiment = sentiment;
            return;
        }
    }

    // If the list is full, return an error
    return;
}

int getSentimentForWord(char *word) {
    int i = 0;
    for (i = 0; sentimentWords[i].word[0] != '\0'; i++) {
        if (strcmp(word, sentimentWords[i].word) == 0) {
            return sentimentWords[i].sentiment;
        }
    }

    // If the word is not found, return -1
    return -1;
}

int main() {
    initializeSentimentWords();

    addSentimentWord("happy", 1);
    addSentimentWord("sad", -1);
    addSentimentWord("angry", -2);
    addSentimentWord("excited", 2);

    int sentiment = getSentimentForWord("happy");
    printf("The sentiment of the word 'happy' is: %d\n", sentiment);

    sentiment = getSentimentForWord("sad");
    printf("The sentiment of the word 'sad' is: %d\n", sentiment);

    sentiment = getSentimentForWord("angry");
    printf("The sentiment of the word 'angry' is: %d\n", sentiment);

    return 0;
}