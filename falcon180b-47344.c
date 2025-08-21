//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_CHARS_PER_WORD 50

typedef struct {
    char word[MAX_CHARS_PER_WORD];
    int count;
} WordCount;

int CompareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount*)a;
    WordCount *wordB = (WordCount*)b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *inputFile;
    char line[1024];
    char *word;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        word = strtok(line, ",.!?;:\"'");

        while (word!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }

            if (i == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Too many unique words.\n");
                    fclose(inputFile);
                    return 1;
                }

                strcpy(wordCounts[numWords].word, word);
                wordCounts[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(inputFile);

    qsort(wordCounts, numWords, sizeof(WordCount), CompareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}