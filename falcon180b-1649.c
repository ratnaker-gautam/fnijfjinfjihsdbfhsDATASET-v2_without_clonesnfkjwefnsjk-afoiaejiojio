//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: sophisticated
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAXLINE 1024
#define MAXWORD 1024

typedef struct {
    char word[MAXWORD];
    int count;
} WordCount;

void initWordCount(WordCount *wc) {
    strcpy(wc->word, "");
    wc->count = 0;
}

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return strcmp(wc1->word, wc2->word);
}

void processLine(char *line, int *numWords, WordCount *wordCounts) {
    char *word = strtok(line, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < *numWords; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == *numWords) {
            initWordCount(&wordCounts[*numWords]);
            strcpy(wordCounts[*numWords].word, word);
            (*numWords)++;
        }
        word = strtok(NULL, " ");
    }
}

void printWordCounts(int numWords, WordCount *wordCounts) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAXLINE];
    int numWords = 0;
    WordCount wordCounts[MAXWORD];
    initWordCount(&wordCounts[0]);

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAXLINE, fp)!= NULL) {
        processLine(line, &numWords, wordCounts);
    }

    fclose(fp);
    printWordCounts(numWords, wordCounts);

    return 0;
}