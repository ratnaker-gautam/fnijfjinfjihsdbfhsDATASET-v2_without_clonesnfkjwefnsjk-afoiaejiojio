//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define NUM_SENTIMENTS 6

typedef struct {
    char *word;
    int count;
} WordCount;

typedef struct {
    char *sentiment;
    int score;
} SentimentScore;

SentimentScore sentiments[NUM_SENTIMENTS] = {
    {"happy", 0},
    {"sad", 0},
    {"angry", 0},
    {"excited", 0},
    {"bored", 0},
    {"confused", 0}
};

void initializeSentiments() {
    for (int i = 0; i < NUM_SENTIMENTS; i++) {
        sentiments[i].score = 0;
    }
}

void addWordToSentiment(char *sentiment, char *word) {
    int len = strlen(word);
    if (len > MAX_WORD_LENGTH) {
        return;
    }
    for (int i = 0; i < strlen(sentiment); i++) {
        if (tolower(sentiment[i]) == tolower(word[0])) {
            sentiments[i].score++;
            return;
        }
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    sentence[strcspn(sentence, "\n")] = '\0';

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        char *word = strtok(token, ",");
        while (word!= NULL) {
            addWordToSentiment("happy", word);
            addWordToSentiment("sad", word);
            addWordToSentiment("angry", word);
            addWordToSentiment("excited", word);
            addWordToSentiment("bored", word);
            addWordToSentiment("confused", word);
            word = strtok(NULL, ",");
        }
        token = strtok(NULL, " ");
    }

    initializeSentiments();

    printf("Sentiment Analysis:\n");
    for (int i = 0; i < NUM_SENTIMENTS; i++) {
        printf("%s: %d\n", sentiments[i].sentiment, sentiments[i].score);
    }

    return 0;
}