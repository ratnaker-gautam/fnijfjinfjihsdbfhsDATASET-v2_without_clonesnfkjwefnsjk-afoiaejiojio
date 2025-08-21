//Falcon-180B DATASET v1.0 Category: Data mining ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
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
    char line[MAX_WORD_LENGTH];
    char *word;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        word = strtok(line, ",.!?;:");

        while (word!= NULL) {
            numWords++;

            if (numWords >= MAX_WORDS) {
                printf("Error: too many words in input file.\n");
                fclose(inputFile);
                return 1;
            }

            if (strlen(word) >= MAX_WORD_LENGTH) {
                printf("Error: word is too long.\n");
                fclose(inputFile);
                return 1;
            }

            strcpy(wordCounts[numWords - 1].word, word);
            wordCounts[numWords - 1].count = 1;

            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(inputFile);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}