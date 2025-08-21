//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    return (*(char **)a - *(char **)b);
}

void countWords(char *line, WordCount *wordCounts, int count) {
    char *word = strtok(line, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < count; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == count) {
            if (count >= MAX_WORD_COUNT) {
                printf("Error: Too many unique words in line.\n");
                exit(1);
            }
            wordCounts[count].word = strdup(word);
            wordCounts[count].count = 1;
            count++;
        }
        word = strtok(NULL, " ");
    }
}

void printWordCounts(WordCount *wordCounts, int count) {
    qsort(wordCounts, count, sizeof(WordCount), compare);
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[MAX_WORD_COUNT];
    int count = 0;

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        countWords(line, wordCounts, count);
    }

    printWordCounts(wordCounts, count);

    return 0;
}