//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 1000
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int CompareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    if (wc1->count > wc2->count)
        return -1;
    else if (wc1->count < wc2->count)
        return 1;
    else
        return 0;
}

int main() {
    FILE *inputFile;
    char inputLine[10000];
    char *token;
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Unable to open input file.\n");
        exit(1);
    }

    while (fgets(inputLine, 10000, inputFile)!= NULL) {
        token = strtok(inputLine, " \n\t\r\f\v,.?!;:");

        while (token!= NULL) {
            if (numWords >= MAX_NUM_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                exit(1);
            }

            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;

            token = strtok(NULL, " \n\t\r\f\v,.?!;:");
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordCount), CompareWords);

    printf("Word Count:\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}