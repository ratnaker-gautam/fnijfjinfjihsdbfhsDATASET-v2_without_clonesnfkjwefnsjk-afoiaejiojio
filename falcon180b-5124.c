//Falcon-180B DATASET v1.0 Category: Educational ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;

    return strcmp(word1->word, word2->word);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LEN];
    int numWords = 0;
    WordFrequency wordFrequencies[MAX_WORDS];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, inputFile)!= NULL) {
        char *word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: too many unique words.\n");
                exit(1);
            }

            int wordIndex = 0;
            while (wordFrequencies[wordIndex].word[0]!= '\0') {
                if (strcmp(word, wordFrequencies[wordIndex].word) == 0) {
                    wordFrequencies[wordIndex].frequency++;
                    break;
                }
                wordIndex++;
            }

            if (wordFrequencies[wordIndex].word[0] == '\0') {
                strcpy(wordFrequencies[wordIndex].word, word);
                wordFrequencies[wordIndex].frequency = 1;
            }

            numWords++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}