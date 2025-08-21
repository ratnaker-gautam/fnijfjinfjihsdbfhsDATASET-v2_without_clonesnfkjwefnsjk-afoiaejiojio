//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 200000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    return strcasecmp(*(char **)a, *(char **)b);
}

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char line[1000];
    char *word;
    WordFrequency *wordFrequencyTable = malloc(MAX_WORDS * sizeof(WordFrequency));

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    inputFile = fopen(argv[1], "r");

    if (inputFile == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    memset(wordFrequencyTable, 0, MAX_WORDS * sizeof(WordFrequency));

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            int wordLength = strlen(word);
            if (wordLength > MAX_WORD_LENGTH) {
                wordLength = MAX_WORD_LENGTH;
            }
            strncpy(wordFrequencyTable[hash(word) % MAX_WORDS].word, word, wordLength);
            wordFrequencyTable[hash(word) % MAX_WORDS].count++;
            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(inputFile);

    qsort(wordFrequencyTable, MAX_WORDS, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordFrequencyTable[i].count > 0) {
            printf("%s: %d\n", wordFrequencyTable[i].word, wordFrequencyTable[i].count);
        }
    }

    free(wordFrequencyTable);

    return 0;
}

int hash(char *word) {
    int hash = 0;
    while (*word) {
        hash = (hash * 31) ^ tolower(*word++);
    }
    return hash;
}