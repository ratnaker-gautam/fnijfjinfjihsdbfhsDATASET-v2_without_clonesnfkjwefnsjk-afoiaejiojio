//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORDS 100

typedef struct {
    char *word;
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    FILE *file = fopen("romeo_and_juliet.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_LINE_SIZE];
    char *words[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char *token = strtok(line, ",.!?;:-_\"'");

        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            words[numWords] = token;
            numWords++;

            token = strtok(NULL, ",.!?;:-_\"'");
        }
    }

    WordFrequency wordFrequencies[numWords];

    for (int i = 0; i < numWords; i++) {
        wordFrequencies[i].word = words[i];
        wordFrequencies[i].count = 1;
    }

    for (int i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (strcmp(wordFrequencies[i].word, wordFrequencies[j].word) == 0) {
                wordFrequencies[i].count += wordFrequencies[j].count;
                wordFrequencies[j] = wordFrequencies[numWords - 1];
                numWords--;
            }
        }
    }

    printWordFrequencies(wordFrequencies, numWords);

    fclose(file);

    return 0;
}