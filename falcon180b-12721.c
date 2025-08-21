//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency *wordFrequencies;
    int numWords;
} TextSummary;

void initializeSummary(TextSummary *summary) {
    summary->wordFrequencies = (WordFrequency *) malloc(MAX_WORDS * sizeof(WordFrequency));
    summary->numWords = 0;
}

void addWord(TextSummary *summary, char *word) {
    int i;
    for (i = 0; i < summary->numWords; i++) {
        if (strcmp(summary->wordFrequencies[i].word, word) == 0) {
            summary->wordFrequencies[i].frequency++;
            return;
        }
    }
    if (summary->numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    summary->wordFrequencies[summary->numWords].word = strdup(word);
    summary->wordFrequencies[summary->numWords].frequency = 1;
    summary->numWords++;
}

void printSummary(TextSummary *summary) {
    int i;
    printf("Text Summary:\n");
    for (i = 0; i < summary->numWords; i++) {
        printf("%s: %d\n", summary->wordFrequencies[i].word, summary->wordFrequencies[i].frequency);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *token;
    TextSummary summary;
    initializeSummary(&summary);
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        token = strtok(input, ",.?!;:");
        while (token!= NULL) {
            addWord(&summary, token);
            token = strtok(NULL, ",.?!;:");
        }
    }
    printSummary(&summary);
    return 0;
}