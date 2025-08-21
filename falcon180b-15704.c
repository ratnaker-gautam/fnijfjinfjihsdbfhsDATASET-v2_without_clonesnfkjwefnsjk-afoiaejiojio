//Falcon-180B DATASET v1.0 Category: Text processing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct WordFrequency *wordA = (struct WordFrequency *)a;
    struct WordFrequency *wordB = (struct WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    struct WordFrequency *wordFrequencyTable = NULL;
    int numWords = 0;
    int i = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            strcpy(word, token);
            token = strtok(NULL, ",.?!;:");

            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }

            wordFrequencyTable = realloc(wordFrequencyTable, (numWords + 1) * sizeof(struct WordFrequency));

            strcpy(wordFrequencyTable[numWords].word, word);
            wordFrequencyTable[numWords].frequency = 1;

            numWords++;
        }
    }

    fclose(inputFile);

    qsort(wordFrequencyTable, numWords, sizeof(struct WordFrequency), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencyTable[i].word, wordFrequencyTable[i].frequency);
    }

    free(wordFrequencyTable);

    return 0;
}