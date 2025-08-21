//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;
    return strcmp(wordA->word, wordB->word);
}

void countWords(FILE* file, WordCount* wordCounts, int numWordCounts) {
    char line[MAX_LINE_LENGTH];
    char* word = NULL;
    int i = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        word = strtok(line, " \t\n\r\f");
        while (word!= NULL) {
            if (i >= numWordCounts) {
                printf("Error: Maximum number of words exceeded.\n");
                exit(1);
            }
            strcpy(wordCounts[i].word, word);
            wordCounts[i].count = 0;
            i++;
            word = strtok(NULL, " \t\n\r\f");
        }
    }
}

void printWordCounts(WordCount* wordCounts, int numWordCounts) {
    qsort(wordCounts, numWordCounts, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWordCounts; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s [filename]\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    WordCount wordCounts[MAX_WORD_LENGTH];
    int numWordCounts = 0;

    countWords(file, wordCounts, MAX_WORD_LENGTH);
    printWordCounts(wordCounts, numWordCounts);

    fclose(file);
    return 0;
}