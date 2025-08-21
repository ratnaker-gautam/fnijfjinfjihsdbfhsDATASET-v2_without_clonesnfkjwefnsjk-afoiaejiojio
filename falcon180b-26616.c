//Falcon-180B DATASET v1.0 Category: Text processing ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char* token = strtok(line, " \t\n\r\f\v,.?!;:");
        while (token!= NULL) {
            numWords++;

            if (numWords >= MAX_WORDS) {
                printf("Too many words!\n");
                fclose(inputFile);
                return 1;
            }

            WordCount* word = &wordCounts[numWords - 1];
            strcpy(word->word, token);
            word->count = 1;

            token = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    fclose(inputFile);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}