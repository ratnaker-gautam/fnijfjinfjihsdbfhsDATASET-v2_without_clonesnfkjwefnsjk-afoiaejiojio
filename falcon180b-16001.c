//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} SentimentAnalysis;

void initializeSentimentAnalysis(SentimentAnalysis* sa) {
    sa->numWords = 0;
}

void addWord(SentimentAnalysis* sa, char* word) {
    if (sa->numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        return;
    }

    WordCount* wc = &sa->words[sa->numWords];
    strcpy(wc->word, word);
    wc->count = 1;

    sa->numWords++;
}

void analyzeSentiment(SentimentAnalysis* sa, char* text) {
    char* token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        addWord(sa, token);
        token = strtok(NULL, ",.?!;:");
    }
}

void printSentimentAnalysis(SentimentAnalysis* sa) {
    for (int i = 0; i < sa->numWords; i++) {
        printf("%s: %d\n", sa->words[i].word, sa->words[i].count);
    }
}

int main() {
    SentimentAnalysis sa;
    initializeSentimentAnalysis(&sa);

    char text[] = "I love this product. It works great and I would definitely recommend it to others.";
    analyzeSentiment(&sa, text);

    printSentimentAnalysis(&sa);

    return 0;
}