//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: dynamic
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
    int totalWords;
} SentimentAnalysis;

void initializeSentimentAnalysis(SentimentAnalysis* analysis) {
    memset(analysis, 0, sizeof(SentimentAnalysis));
}

void addWord(SentimentAnalysis* analysis, char* word) {
    int i;
    for (i = 0; i < analysis->totalWords; i++) {
        if (strcmp(analysis->words[i].word, word) == 0) {
            analysis->words[i].count++;
            return;
        }
    }
    if (analysis->totalWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(analysis->words[analysis->totalWords].word, word);
    analysis->words[analysis->totalWords].count = 1;
    analysis->totalWords++;
}

void analyzeSentiment(SentimentAnalysis* analysis, char* text) {
    char word[MAX_WORD_LENGTH];
    char* token;
    int i;

    initializeSentimentAnalysis(analysis);

    token = strtok(text, ",.!?;:");
    while (token!= NULL) {
        strcpy(word, token);
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }
        addWord(analysis, word);
        token = strtok(NULL, ",.!?;:");
    }
}

void printSentimentAnalysis(SentimentAnalysis* analysis) {
    int i;

    printf("Total words: %d\n", analysis->totalWords);
    for (i = 0; i < analysis->totalWords; i++) {
        printf("%s: %d\n", analysis->words[i].word, analysis->words[i].count);
    }
}

int main() {
    SentimentAnalysis analysis;
    char text[1000];

    printf("Enter text to analyze: ");
    fgets(text, sizeof(text), stdin);

    analyzeSentiment(&analysis, text);
    printSentimentAnalysis(&analysis);

    return 0;
}