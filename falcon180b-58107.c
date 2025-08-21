//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct Word {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void* a, const void* b) {
    struct Word* wordA = (struct Word*)a;
    struct Word* wordB = (struct Word*)b;

    return strcmp(wordA->word, wordB->word);
}

void calculateFrequencies(struct Word* words, int numWords) {
    for (int i = 0; i < numWords; i++) {
        words[i].frequency = 1;
    }

    for (int i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[i].frequency++;
            }
        }
    }
}

void printFrequencies(struct Word* words, int numWords) {
    qsort(words, numWords, sizeof(struct Word), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    struct Word words[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char* word = strtok(line, ",.?!");

        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            strcpy(words[numWords].word, word);
            numWords++;

            word = strtok(NULL, ",.?!");
        }
    }

    fclose(inputFile);

    calculateFrequencies(words, numWords);
    printFrequencies(words, numWords);

    return 0;
}