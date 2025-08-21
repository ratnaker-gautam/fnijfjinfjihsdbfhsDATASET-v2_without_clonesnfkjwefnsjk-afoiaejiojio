//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_SENTENCES 1000
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} Sentiment;

void initSentiment(Sentiment* sentiment) {
    sentiment->numWords = 0;
}

void addWord(Sentiment* sentiment, char* word) {
    int i;
    for (i = 0; i < sentiment->numWords; i++) {
        if (strcmp(sentiment->words[i].word, word) == 0) {
            sentiment->words[i].count++;
            return;
        }
    }
    if (sentiment->numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(sentiment->words[sentiment->numWords].word, word);
    sentiment->words[sentiment->numWords].count = 1;
    sentiment->numWords++;
}

void printSentiment(Sentiment* sentiment) {
    int i;
    printf("Sentiment Analysis:\n");
    for (i = 0; i < sentiment->numWords; i++) {
        printf("%s: %d\n", sentiment->words[i].word, sentiment->words[i].count);
    }
}

int main() {
    FILE* inputFile;
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int numSentences = 0;
    Sentiment sentiment;

    initSentiment(&sentiment);

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        numSentences++;
        char* token = strtok(sentence, " ");
        while (token!= NULL) {
            strcpy(word, token);
            addWord(&sentiment, word);
            token = strtok(NULL, " ");
        }
    }

    fclose(inputFile);

    printSentiment(&sentiment);

    return 0;
}