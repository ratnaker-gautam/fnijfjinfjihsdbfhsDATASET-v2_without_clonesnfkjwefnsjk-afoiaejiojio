//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} SentimentAnalysis;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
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

    strncpy(analysis->words[analysis->numWords].word, word, MAX_WORD_LENGTH);
    analysis->words[analysis->numWords].count = 1;
    analysis->numWords++;
}

void printWords(SentimentAnalysis *analysis) {
    qsort(analysis->words, analysis->numWords, sizeof(WordCount), compareWords);

    printf("Word\tCount\n");
    for (int i = 0; i < analysis->numWords; i++) {
        printf("%s\t%d\n", analysis->words[i].word, analysis->words[i].count);
    }
}

int main() {
    SentimentAnalysis analysis = {0};
    char word[MAX_WORD_LENGTH];

    while (fgets(word, MAX_WORD_LENGTH, stdin)!= NULL) {
        addWord(&analysis, word);
    }

    printWords(&analysis);

    return 0;
}