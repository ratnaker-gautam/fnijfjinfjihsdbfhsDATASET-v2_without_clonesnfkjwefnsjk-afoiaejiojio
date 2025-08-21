//Falcon-180B DATASET v1.0 Category: Text processing ; Style: artistic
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

    return strcmp(wc1->word, wc2->word);
}

void printTopWords(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    printf("Top %d words:\n", numWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LEN, inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: too many words.\n");
                fclose(inputFile);
                return 1;
            }

            strcpy(wordCounts[numWords].word, token);
            wordCounts[numWords].count = 1;
            numWords++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printTopWords(wordCounts, numWords);

    return 0;
}