//Falcon-180B DATASET v1.0 Category: Educational ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    WordCount* wordA = (WordCount*)a;
    WordCount* wordB = (WordCount*)b;
    return strcmp(wordA->word, wordB->word);
}

void readWords(FILE* file, WordCount* words, int maxWords) {
    char line[MAX_WORD_LENGTH];
    char* word;
    int i = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (i >= maxWords) {
                break;
            }
            strcpy(words[i].word, word);
            words[i].count = 1;
            i++;
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void printWords(WordCount* words, int numWords) {
    qsort(words, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE* inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE* outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(inputFile);
        return 1;
    }

    WordCount words[1000];
    int numWords = 0;

    readWords(inputFile, words, sizeof(words)/sizeof(WordCount));
    printWords(words, numWords);

    fclose(inputFile);
    fclose(outputFile);

    return 0;
}