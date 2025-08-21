//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordFrequency;

void initializeFrequency(WordFrequency* frequency) {
    frequency->count = 0;
}

int compareWords(const void* a, const void* b) {
    const WordFrequency* word1 = a;
    const WordFrequency* word2 = b;
    return strcmp(word1->word, word2->word);
}

void printFrequency(WordFrequency* frequency, int numWords) {
    qsort(frequency, numWords, sizeof(WordFrequency), compareWords);
    printf("Frequency of words:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", frequency[i].word, frequency[i].count);
    }
}

int main() {
    FILE* file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    char line[MAX_LINE_SIZE];
    WordFrequency frequency[MAX_LINE_SIZE];
    int numWords = 0;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char* wordStart = line;
        char* wordEnd = strtok(line, ",.?!;:");
        while (wordEnd!= NULL) {
            int wordSize = strlen(wordStart);
            if (wordSize > MAX_WORD_SIZE) {
                wordSize = MAX_WORD_SIZE;
            }
            strncpy(frequency[numWords].word, wordStart, wordSize);
            frequency[numWords].word[wordSize] = '\0';
            frequency[numWords].count++;
            numWords++;
            wordStart = wordEnd + 1;
            wordEnd = strtok(wordStart, ",.?!;:");
        }
    }

    fclose(file);
    printFrequency(frequency, numWords);

    return 0;
}