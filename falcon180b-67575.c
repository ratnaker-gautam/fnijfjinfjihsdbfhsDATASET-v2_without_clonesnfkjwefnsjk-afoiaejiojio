//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void* a, const void* b) {
    struct WordFrequency* wordA = (struct WordFrequency*)a;
    struct WordFrequency* wordB = (struct WordFrequency*)b;
    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(struct WordFrequency* wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(struct WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    char buffer[MAX_WORD_LENGTH];
    struct WordFrequency wordFrequencies[MAX_WORDS] = {{0}};
    int numWords = 0;

    while (fscanf(inputFile, "%s", buffer)!= EOF) {
        int length = strlen(buffer);
        if (length > MAX_WORD_LENGTH) {
            printf("Warning: word '%s' is too long and will be truncated.\n", buffer);
            length = MAX_WORD_LENGTH;
        }
        strncpy(wordFrequencies[numWords].word, buffer, length);
        wordFrequencies[numWords].frequency++;
        numWords++;
    }

    fclose(inputFile);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}