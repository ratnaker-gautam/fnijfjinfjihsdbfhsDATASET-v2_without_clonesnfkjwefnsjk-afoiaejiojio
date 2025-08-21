//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

int main(int argc, char* argv[]) {
    FILE* inputFile;
    char line[1000];
    char* word;
    int wordCount = 0;
    WordFrequency frequencies[MAX_WORDS];
    int frequencyCount = 0;

    if (argc < 2) {
        printf("Usage: %s [filename]\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            if (wordCount >= MAX_WORDS) {
                printf("Error: Too many words in file\n");
                fclose(inputFile);
                return 1;
            }
            if (strlen(word) > MAX_WORD_LENGTH) {
                printf("Error: Word '%s' is too long\n", word);
                fclose(inputFile);
                return 1;
            }
            strcpy(frequencies[wordCount].word, word);
            frequencies[wordCount].count = 0;
            wordCount++;
            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(inputFile);

    qsort(frequencies, wordCount, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", frequencies[i].word, frequencies[i].count);
    }

    return 0;
}