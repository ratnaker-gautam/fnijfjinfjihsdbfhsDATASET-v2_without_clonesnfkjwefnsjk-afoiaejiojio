//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 64
#define THRESHOLD 5

typedef struct {
    char *word;
    int count;
} WordCount;

void countWords(char *line, WordCount *wordCounts, int numWordCounts) {
    char *word = strtok(line, ",.!?;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < numWordCounts; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == numWordCounts) {
            wordCounts[numWordCounts].word = strdup(word);
            wordCounts[numWordCounts].count = 1;
            numWordCounts++;
        }
        word = strtok(NULL, ",.!?;:");
    }
}

void printWordCounts(WordCount *wordCounts, int numWordCounts) {
    int i;
    for (i = 0; i < numWordCounts; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LEN];
    WordCount wordCounts[MAX_WORD_LEN];
    int numWordCounts = 0;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        countWords(line, wordCounts, numWordCounts);
    }

    fclose(fp);

    printWordCounts(wordCounts, numWordCounts);

    return 0;
}