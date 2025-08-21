//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    int totalWords = 0;
    WordFrequency wordFrequencies[MAX_WORDS];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        totalWords += countWords(line, wordFrequencies);
    }

    qsort(wordFrequencies, totalWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    fclose(inputFile);

    return 0;
}

int countWords(const char *line, WordFrequency wordFrequencies[]) {
    char *token;
    int wordCount = 0;

    token = strtok(line, ",.!?;:\"'");

    while (token!= NULL) {
        int wordLength = strlen(token);

        if (wordLength <= MAX_WORD_LENGTH) {
            strcpy(wordFrequencies[wordCount].word, token);
            wordFrequencies[wordCount].frequency++;
            wordCount++;
        }

        token = strtok(NULL, ",.!?;:\"'");
    }

    return wordCount;
}