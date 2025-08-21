//Falcon-180B DATASET v1.0 Category: Text processing ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LEN];
    char *word;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        fprintf(stderr, "Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, inputFile)!= NULL) {
        word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                fprintf(stderr, "Error: too many words in input file.\n");
                exit(1);
            }

            strcpy(wordCounts[numWords].word, word);
            wordCounts[numWords].count = 1;
            numWords++;

            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    fclose(inputFile);

    return 0;
}