//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCES 1000
#define SENTENCE_BUFFER_SIZE 2048

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    printf("Word\t\tCount\n");
    printf("----\t\t-----\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *fp;
    char sentence[SENTENCE_BUFFER_SIZE];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORD_LENGTH];
    int numWords = 0;
    int sentenceCount = 0;
    int wordCount = 0;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(sentence, SENTENCE_BUFFER_SIZE, fp)!= NULL) {
        sentenceCount++;
        char *token = strtok(sentence, ",.?!;:");
        while (token!= NULL) {
            wordCount++;
            strcpy(word, token);
            int len = strlen(word);
            if (len > MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH;
            }
            if (numWords >= MAX_WORD_LENGTH) {
                printf("Error: Too many words.\n");
                exit(1);
            }
            strncpy(wordCounts[numWords].word, word, len);
            wordCounts[numWords].word[len] = '\0';
            wordCounts[numWords].count = 1;
            numWords++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    printf("Total words: %d\n", wordCount);
    printf("Total sentences: %d\n", sentenceCount);
    printWordCounts(wordCounts, numWords);

    return 0;
}