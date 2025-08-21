//Falcon-180B DATASET v1.0 Category: Data mining ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char *word;
    struct WordFrequency *wordFrequencies;
    int numWords = 0;
    int maxFrequency = 0;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    wordFrequencies = malloc(MAX_WORDS * sizeof(struct WordFrequency));
    if (wordFrequencies == NULL) {
        printf("Error allocating memory.\n");
        fclose(inputFile);
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            strcpy(wordFrequencies[numWords].word, word);
            wordFrequencies[numWords].frequency = 1;

            numWords++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(wordFrequencies, numWords, sizeof(struct WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);

        if (wordFrequencies[i].frequency > maxFrequency) {
            maxFrequency = wordFrequencies[i].frequency;
        }
    }

    printf("\nMaximum frequency: %d\n", maxFrequency);

    free(wordFrequencies);

    return 0;
}