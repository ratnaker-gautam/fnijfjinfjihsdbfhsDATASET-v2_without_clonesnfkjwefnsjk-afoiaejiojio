//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORD_LENGTH];
    int numWords;
} SentenceCount;

void initSentenceCount(SentenceCount *sentenceCount) {
    memset(sentenceCount->words, 0, sizeof(WordCount) * MAX_WORD_LENGTH);
    sentenceCount->numWords = 0;
}

void addWord(SentenceCount *sentenceCount, char *word) {
    int i;
    for (i = 0; i < sentenceCount->numWords; i++) {
        if (strcmp(sentenceCount->words[i].word, word) == 0) {
            sentenceCount->words[i].count++;
            return;
        }
    }
    if (sentenceCount->numWords >= MAX_WORD_LENGTH) {
        printf("Error: maximum number of words reached\n");
        exit(1);
    }
    strcpy(sentenceCount->words[sentenceCount->numWords].word, word);
    sentenceCount->words[sentenceCount->numWords].count = 1;
    sentenceCount->numWords++;
}

void printSentenceCount(SentenceCount *sentenceCount) {
    int i;
    for (i = 0; i < sentenceCount->numWords; i++) {
        printf("%s: %d\n", sentenceCount->words[i].word, sentenceCount->words[i].count);
    }
}

int main(int argc, char *argv[]) {
    SentenceCount sentenceCount;
    initSentenceCount(&sentenceCount);
    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        char *token = strtok(sentence, ",.?!;:");
        while (token!= NULL) {
            addWord(&sentenceCount, token);
            token = strtok(NULL, ",.?!;:");
        }
    }
    printSentenceCount(&sentenceCount);
    return 0;
}