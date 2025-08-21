//Falcon-180B DATASET v1.0 Category: Text processing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency *frequencies, int numWords) {
    qsort(frequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }
}

int main() {
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordFrequency frequencies[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char *word = strtok(line, " ");

        while (word!= NULL) {
            int index = 0;
            while (index < numWords && strcmp(frequencies[index].word, word)!= 0) {
                index++;
            }

            if (index == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }

                strcpy(frequencies[numWords].word, word);
                frequencies[numWords].count = 1;
                numWords++;
            } else {
                frequencies[index].count++;
            }

            word = strtok(NULL, " ");
        }
    }

    fclose(inputFile);

    printWordFrequencies(frequencies, numWords);

    return 0;
}