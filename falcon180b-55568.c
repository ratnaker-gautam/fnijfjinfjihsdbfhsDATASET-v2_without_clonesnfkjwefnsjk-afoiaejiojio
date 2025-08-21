//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: energetic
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
    return strcmp(*(char **)a, *(char **)b);
}

void readWords(FILE *file, WordCount *wordCounts, int *numWords) {
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        int index = 0;
        while (index < *numWords && strcmp(wordCounts[index].word, word)!= 0) {
            index++;
        }
        if (index == *numWords) {
            (*numWords)++;
            realloc(wordCounts, sizeof(WordCount) * (*numWords));
            strcpy(wordCounts[*numWords - 1].word, word);
            wordCounts[*numWords - 1].count = 0;
        }
        wordCounts[index].count++;
    }
}

void writeWords(FILE *file, WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        fprintf(file, "%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    FILE *outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        printf("Error: could not open output file.\n");
        fclose(inputFile);
        return 1;
    }

    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    readWords(inputFile, wordCounts, &numWords);

    writeWords(outputFile, wordCounts, numWords);

    fclose(inputFile);
    fclose(outputFile);

    return 0;
}