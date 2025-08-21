//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compare(const void *a, const void *b) {
    const WordFrequency *word1 = a;
    const WordFrequency *word2 = b;

    if (word1->frequency > word2->frequency) {
        return -1;
    } else if (word1->frequency < word2->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *inputFile;
    char inputBuffer[1000];
    WordFrequency wordFrequencyTable[MAX_WORDS];
    int wordCount = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        char *word = strtok(inputBuffer, ",.?!;:");

        while (word!= NULL) {
            int i;
            for (i = 0; i < wordCount; i++) {
                if (strcmp(wordFrequencyTable[i].word, word) == 0) {
                    wordFrequencyTable[i].frequency++;
                    break;
                }
            }

            if (i == wordCount) {
                if (wordCount == MAX_WORDS) {
                    printf("Error: Maximum number of words exceeded.\n");
                    exit(1);
                }

                strncpy(wordFrequencyTable[wordCount].word, word, MAX_WORD_LENGTH);
                wordFrequencyTable[wordCount].frequency = 1;
                wordCount++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(wordFrequencyTable, wordCount, sizeof(WordFrequency), compare);

    printf("Word\tFrequency\n");

    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", wordFrequencyTable[i].word, wordFrequencyTable[i].frequency);
    }

    return 0;
}