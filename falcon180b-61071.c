//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 20
#define MAX_SENTIMENT_WORDS 100
#define MAX_SENTENCES 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} SentimentWord;

typedef struct {
    SentimentWord words[MAX_SENTIMENT_WORDS];
    int totalWords;
} Sentiment;

void initSentiment(Sentiment* sentiment) {
    memset(sentiment->words, 0, sizeof(SentimentWord) * MAX_SENTIMENT_WORDS);
    sentiment->totalWords = 0;
}

void addSentence(Sentiment* sentiment, char* sentence) {
    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        SentimentWord* word = NULL;
        for (int i = 0; i < sentiment->totalWords; i++) {
            if (strcmp(token, sentiment->words[i].word) == 0) {
                word = &sentiment->words[i];
                break;
            }
        }
        if (word == NULL) {
            if (sentiment->totalWords >= MAX_SENTIMENT_WORDS) {
                printf("Error: Maximum number of sentiment words reached.\n");
                exit(1);
            }
            word = &sentiment->words[sentiment->totalWords++];
            strcpy(word->word, token);
        }
        word->count++;
        token = strtok(NULL, " ");
    }
}

void printSentiment(Sentiment* sentiment) {
    for (int i = 0; i < sentiment->totalWords; i++) {
        SentimentWord* word = &sentiment->words[i];
        printf("%s: %d\n", word->word, word->count);
    }
}

int main() {
    Sentiment sentiment;
    initSentiment(&sentiment);

    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        addSentence(&sentiment, sentence);
    }

    printSentiment(&sentiment);

    return 0;
}