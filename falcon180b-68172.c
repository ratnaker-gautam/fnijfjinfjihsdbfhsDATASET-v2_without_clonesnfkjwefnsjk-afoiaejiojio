//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS_IN_SENTENCE 50

typedef struct {
    char word[MAX_SENTENCE_LENGTH];
    int count;
} WordCount;

void initializeWordCount(WordCount *wordCount) {
    wordCount->count = 0;
    strcpy(wordCount->word, "");
}

void updateWordCount(WordCount *wordCount, char *word) {
    strcat(wordCount->word, " ");
    strcat(wordCount->word, word);
    wordCount->count++;
}

int compareWords(const void *a, const void *b) {
    WordCount *wordCountA = (WordCount *)a;
    WordCount *wordCountB = (WordCount *)b;

    return wordCountB->count - wordCountA->count;
}

void printSummary(char *filename, WordCount *wordCounts, int numWords) {
    printf("Summary of %s:\n", filename);
    printf("Total number of words: %d\n", numWords);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    int i;
    for (i = 0; i < numWords && wordCounts[i].count > 0; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    int numWords = 0;
    WordCount wordCounts[MAX_WORDS_IN_SENTENCE];
    initializeWordCount(&wordCounts[numWords]);

    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_SENTENCE_LENGTH];
    char *token;

    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)!= NULL) {
        numWords += countWords(sentence, wordCounts, numWords);
    }

    fclose(file);

    printSummary(argv[1], wordCounts, numWords);

    return 0;
}

int countWords(char *sentence, WordCount *wordCounts, int numWords) {
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        if (numWords >= MAX_WORDS_IN_SENTENCE) {
            printf("Warning: Reached maximum number of words (%d)\n", MAX_WORDS_IN_SENTENCE);
            break;
        }

        updateWordCount(&wordCounts[numWords], token);
        numWords++;

        token = strtok(NULL, " ");
    }

    return numWords;
}