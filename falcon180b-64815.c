//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_WORDS];
    int numWords;
} SentimentAnalysis;

void initializeSentimentAnalysis(SentimentAnalysis* sa) {
    sa->numWords = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        sa->words[i].count = 0;
        strcpy(sa->words[i].word, "");
    }
}

void addWord(SentimentAnalysis* sa, char* word) {
    for (int i = 0; i < sa->numWords; i++) {
        if (strcmp(sa->words[i].word, word) == 0) {
            sa->words[i].count++;
            return;
        }
    }
    if (sa->numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words exceeded.\n");
        exit(1);
    }
    strcpy(sa->words[sa->numWords].word, word);
    sa->words[sa->numWords].count = 1;
    sa->numWords++;
}

void printSentimentAnalysis(SentimentAnalysis* sa) {
    printf("Sentiment Analysis:\n");
    for (int i = 0; i < sa->numWords; i++) {
        printf("%s: %d\n", sa->words[i].word, sa->words[i].count);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    SentimentAnalysis sa;
    initializeSentimentAnalysis(&sa);

    printf("Enter a sentence:\n");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    char* token = strtok(sentence, ",.?!;:");
    while (token!= NULL) {
        addWord(&sa, token);
        token = strtok(NULL, ",.?!;:");
    }

    printSentimentAnalysis(&sa);

    return 0;
}