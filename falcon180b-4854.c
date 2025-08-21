//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareFrequency(const void* a, const void* b) {
    const WordFrequency* wordA = a;
    const WordFrequency* wordB = b;

    if (wordA->frequency > wordB->frequency)
        return -1;
    else if (wordA->frequency < wordB->frequency)
        return 1;
    else
        return 0;
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int wordLength = strlen(word);
            if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                WordFrequency* frequencyTable = malloc(sizeof(WordFrequency) * MAX_WORDS);
                int numWords = 0;

                for (int i = 0; i < numWords; i++) {
                    if (strcmp(frequencyTable[i].word, word) == 0) {
                        frequencyTable[i].frequency++;
                        break;
                    }
                }

                if (numWords == MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }

                qsort(frequencyTable, numWords, sizeof(WordFrequency), compareFrequency);

                for (int i = 0; i < numWords; i++) {
                    printf("%s: %d\n", frequencyTable[i].word, frequencyTable[i].frequency);
                }

                free(frequencyTable);
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    return 0;
}