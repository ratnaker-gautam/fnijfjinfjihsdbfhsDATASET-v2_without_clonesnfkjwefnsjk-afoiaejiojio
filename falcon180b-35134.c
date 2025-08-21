//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} SentimentAnalysis;

void initSentimentAnalysis(SentimentAnalysis *analysis) {
    analysis->numWords = 0;
}

void addWord(SentimentAnalysis *analysis, char *word) {
    int i;
    for (i = 0; i < analysis->numWords; i++) {
        if (strcmp(analysis->words[i].word, word) == 0) {
            analysis->words[i].count++;
            return;
        }
    }
    if (analysis->numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(analysis->words[analysis->numWords].word, word);
    analysis->words[analysis->numWords].count = 1;
    analysis->numWords++;
}

void printSentimentAnalysis(SentimentAnalysis *analysis) {
    int i;
    for (i = 0; i < analysis->numWords; i++) {
        printf("%s: %d\n", analysis->words[i].word, analysis->words[i].count);
    }
}

int main() {
    char line[MAX_WORD_LENGTH];
    SentimentAnalysis analysis;
    initSentimentAnalysis(&analysis);

    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            addWord(&analysis, token);
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printSentimentAnalysis(&analysis);

    return 0;
}