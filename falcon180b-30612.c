//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: puzzling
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

void initializeSentimentAnalysis(SentimentAnalysis *analysis) {
    analysis->numWords = 0;
}

void addWord(SentimentAnalysis *analysis, char *word) {
    WordCount *existingWord = NULL;
    for (int i = 0; i < analysis->numWords; i++) {
        if (strcmp(analysis->words[i].word, word) == 0) {
            existingWord = &analysis->words[i];
            break;
        }
    }
    if (existingWord == NULL) {
        if (analysis->numWords >= MAX_WORDS) {
            printf("Error: Maximum number of words reached.\n");
            exit(1);
        }
        strcpy(analysis->words[analysis->numWords].word, word);
        analysis->words[analysis->numWords].count = 1;
        analysis->numWords++;
    } else {
        existingWord->count++;
    }
}

void printSentimentAnalysis(SentimentAnalysis *analysis) {
    printf("Sentiment Analysis:\n");
    for (int i = 0; i < analysis->numWords; i++) {
        printf("%s: %d\n", analysis->words[i].word, analysis->words[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *word;
    SentimentAnalysis analysis;
    initializeSentimentAnalysis(&analysis);

    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        word = strtok(input, ",.!?;:");
        while (word!= NULL) {
            addWord(&analysis, word);
            word = strtok(NULL, ",.!?;:");
        }
    }

    printSentimentAnalysis(&analysis);

    return 0;
}