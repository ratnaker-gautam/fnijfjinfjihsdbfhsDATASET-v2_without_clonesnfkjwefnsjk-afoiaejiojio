//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int CompareWords(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *inputFile;
    char line[1024];
    char *word;
    WordFrequency *wordFrequencies[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, 1024, inputFile)!= NULL) {
        word = strtok(line, ",.?!;:\"'");

        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }

            WordFrequency *newWord = (WordFrequency *)malloc(sizeof(WordFrequency));
            strcpy(newWord->word, word);
            newWord->count = 1;

            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(wordFrequencies[i]->word, word) == 0) {
                    wordFrequencies[i]->count++;
                    break;
                }
            }

            if (i == numWords) {
                qsort(wordFrequencies, numWords, sizeof(WordFrequency *), CompareWords);
                wordFrequencies[numWords++] = newWord;
            }

            word = strtok(NULL, ",.?!;:\"'");
        }
    }

    fclose(inputFile);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequencies[i]->word, wordFrequencies[i]->count);
    }

    return 0;
}