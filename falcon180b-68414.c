//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void addWord(WordCount* wordCounts, int count, char* word) {
    int i;
    for (i = 0; i < count; i++) {
        strcpy(wordCounts[i].word, word);
        wordCounts[i].count = 1;
    }
}

int compareWords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

void printWords(WordCount* wordCounts, int count) {
    qsort(wordCounts, count, sizeof(WordCount), compareWords);
    printf("Word Counts:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE* file;
    char line[1000];
    char* word;
    WordCount wordCounts[MAX_WORD_COUNT];
    int count = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, " ");
        while (word!= NULL) {
            if (count >= MAX_WORD_COUNT) {
                printf("Maximum word count reached.\n");
                break;
            }
            addWord(wordCounts, count++, word);
            word = strtok(NULL, " ");
        }
    }

    fclose(file);

    printWords(wordCounts, count);

    return 0;
}