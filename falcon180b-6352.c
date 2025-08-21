//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *) a;
    WordCount *wc2 = (WordCount *) b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *inputFile;
    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[256];
    int numWords = 0;

    memset(wordCounts, 0, sizeof(wordCounts));

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        char *token = strtok(line, ",.?!");

        while (token!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }

            if (i == numWords) {
                if (numWords >= 256) {
                    printf("Error: Too many unique words.\n");
                    exit(1);
                }

                strncpy(wordCounts[numWords].word, token, MAX_WORD_LENGTH - 1);
                wordCounts[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
                wordCounts[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, ",.?!");
        }
    }

    fclose(inputFile);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}