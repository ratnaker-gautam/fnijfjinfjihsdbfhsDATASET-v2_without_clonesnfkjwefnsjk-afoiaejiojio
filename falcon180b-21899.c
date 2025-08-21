//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define NUM_WORDS 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void processLine(char* line, WordCount words[NUM_WORDS]) {
    char* word = strtok(line, " \t\r\n\f\v");
    int i = 0;

    while (word!= NULL && i < NUM_WORDS) {
        WordCount* wc = &words[i];
        strcpy(wc->word, word);
        wc->count++;
        i++;
        word = strtok(NULL, " \t\r\n\f\v");
    }
}

int compareWords(const void* a, const void* b) {
    WordCount* wc1 = (WordCount*)a;
    WordCount* wc2 = (WordCount*)b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

void printTopWords(WordCount words[NUM_WORDS], int numWords) {
    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Top %d words:\n", numWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE* fp;
    char line[MAX_LINE_LENGTH];
    WordCount words[NUM_WORDS];
    int numWords = 0;

    fp = fopen("logfile.txt", "r");

    if (fp == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        processLine(line, words);
        numWords++;

        if (numWords == NUM_WORDS) {
            break;
        }
    }

    fclose(fp);
    printTopWords(words, numWords);

    return 0;
}