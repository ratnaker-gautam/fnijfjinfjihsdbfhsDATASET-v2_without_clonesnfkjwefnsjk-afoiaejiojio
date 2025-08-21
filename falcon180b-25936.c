//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 50
#define MAX_SENTENCES 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    int numSentences;
    int totalWords;
    WordFrequency words[MAX_WORD_LENGTH];
} TextSummary;

void initializeSummary(TextSummary* summary) {
    summary->numSentences = 0;
    summary->totalWords = 0;
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        summary->words[i].frequency = 0;
    }
}

void addSentence(TextSummary* summary, char* sentence) {
    char* token = strtok(sentence, ",.?!");
    while (token!= NULL) {
        int wordLength = strlen(token);
        if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
            WordFrequency* word = &summary->words[wordLength - 1];
            word->frequency++;
            summary->totalWords++;
        }
        token = strtok(NULL, ",.?!");
    }
    summary->numSentences++;
}

void printSummary(TextSummary* summary) {
    printf("Number of sentences: %d\n", summary->numSentences);
    printf("Total words: %d\n", summary->totalWords);
    printf("Word frequencies:\n");
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (summary->words[i].frequency > 0) {
            printf("%s: %d\n", summary->words[i].word, summary->words[i].frequency);
        }
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    TextSummary summary;
    initializeSummary(&summary);

    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        addSentence(&summary, sentence);
    }

    fclose(inputFile);
    printSummary(&summary);

    return 0;
}