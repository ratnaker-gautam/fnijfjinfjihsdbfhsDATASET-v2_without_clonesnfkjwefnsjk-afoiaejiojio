//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} SentimentAnalysis;

void initializeSentimentAnalysis(SentimentAnalysis *sa) {
    sa->numWords = 0;
}

void addWord(SentimentAnalysis *sa, char *word) {
    int i;
    for (i = 0; i < sa->numWords; i++) {
        if (strcmp(word, sa->words[i].word) == 0) {
            sa->words[i].count++;
            return;
        }
    }
    if (sa->numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        return;
    }
    strcpy(sa->words[sa->numWords].word, word);
    sa->words[sa->numWords].count = 1;
    sa->numWords++;
}

void printSentimentAnalysis(SentimentAnalysis *sa) {
    int i;
    for (i = 0; i < sa->numWords; i++) {
        printf("%s: %d\n", sa->words[i].word, sa->words[i].count);
    }
}

int main() {
    char input[1000];
    char word[MAX_WORD_LENGTH];
    SentimentAnalysis sa;
    initializeSentimentAnalysis(&sa);

    printf("Enter text to analyze:\n");
    fgets(input, 1000, stdin);

    char *token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        if (strlen(token) > MAX_WORD_LENGTH) {
            printf("Error: Word too long.\n");
        } else {
            strcpy(word, token);
            addWord(&sa, word);
        }
        token = strtok(NULL, ",.?!;:");
    }

    printSentimentAnalysis(&sa);

    return 0;
}