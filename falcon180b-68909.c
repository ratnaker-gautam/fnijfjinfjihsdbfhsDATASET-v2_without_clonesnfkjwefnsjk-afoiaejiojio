//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_WORDS];
    int numWords;
} SentimentAnalysis;

char* readSentence(FILE* file) {
    char sentence[MAX_SENTENCE_LENGTH];
    fgets(sentence, MAX_SENTENCE_LENGTH, file);
    char* trimmed = strtok(sentence, "\n");
    return trimmed;
}

void addWord(SentimentAnalysis* analysis, char* word) {
    for (int i = 0; i < analysis->numWords; i++) {
        if (strcmp(analysis->words[i].word, word) == 0) {
            analysis->words[i].count++;
            return;
        }
    }
    if (analysis->numWords >= MAX_WORDS) {
        printf("Error: Too many unique words.\n");
        exit(1);
    }
    strcpy(analysis->words[analysis->numWords].word, word);
    analysis->words[analysis->numWords].count = 1;
    analysis->numWords++;
}

void analyzeSentiment(SentimentAnalysis* analysis) {
    for (int i = 0; i < analysis->numWords; i++) {
        char* word = analysis->words[i].word;
        int count = analysis->words[i].count;
        if (count > 0) {
            printf("%s: %d\n", word, count);
        }
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }
    SentimentAnalysis analysis = {0};
    char* sentence;
    while ((sentence = readSentence(inputFile))!= NULL) {
        char* word = strtok(sentence, " ");
        while (word!= NULL) {
            addWord(&analysis, word);
            word = strtok(NULL, " ");
        }
    }
    fclose(inputFile);
    analyzeSentiment(&analysis);
    return 0;
}