//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    WordCount* wordA = (WordCount*)a;
    WordCount* wordB = (WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char* argv[]) {
    FILE* inputFile;
    char line[MAX_LINE_LENGTH];
    WordCount* wordCounts = NULL;
    int numWords = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            WordCount* wordCount = (WordCount*)malloc(sizeof(WordCount));
            strcpy(wordCount->word, word);
            wordCount->count = 1;

            WordCount* existingWord = bsearch(wordCount, wordCounts, numWords, sizeof(WordCount), compareWords);
            if (existingWord == NULL) {
                wordCounts = (WordCount*)realloc(wordCounts, sizeof(WordCount) * (numWords + 1));
                memcpy(wordCounts + numWords, wordCount, sizeof(WordCount));
                numWords++;
            } else {
                existingWord->count++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    free(wordCounts);

    return 0;
}