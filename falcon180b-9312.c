//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 64
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *w1 = (WordCount *)a;
    WordCount *w2 = (WordCount *)b;
    return strcmp(w1->word, w2->word);
}

void readLogFile(const char *filename, WordCount *wordCounts) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        char *p = strtok(line, " \t\n\r\f\v");
        while (p!= NULL) {
            strcpy(word, p);
            if (strlen(word) > MAX_WORD_LEN - 1) {
                word[MAX_WORD_LEN - 1] = '\0';
            }
            WordCount *wc = bsearch(word, wordCounts, MAX_WORD_COUNT, sizeof(WordCount), compareWords);
            if (wc == NULL) {
                if (wordCounts[0].word[0] == '\0') {
                    strcpy(wc->word, word);
                    wc->count = 1;
                } else {
                    printf("Error: too many unique words in file\n");
                    exit(1);
                }
            } else {
                wc->count++;
            }
            p = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);
}

void printWordCounts(WordCount *wordCounts) {
    printf("Word\tCount\n");
    for (int i = 0; i < MAX_WORD_COUNT; i++) {
        if (wordCounts[i].word[0]!= '\0') {
            printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    WordCount wordCounts[MAX_WORD_COUNT];
    memset(wordCounts, 0, sizeof(wordCounts));

    readLogFile("logfile.txt", wordCounts);
    printWordCounts(wordCounts);

    return 0;
}