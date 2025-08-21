//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initializeWordFrequency(WordFrequency *wordFreq) {
    for (int i = 0; i < MAX_WORDS; ++i) {
        wordFreq[i].count = 0;
        memset(wordFreq[i].word, 0, sizeof(wordFreq[i].word));
    }
}

int findWord(WordFrequency *wordFreq, const char *word, int numWords) {
    for (int i = 0; i < numWords; ++i) {
        if (strcmp(wordFreq[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addWord(WordFrequency *wordFreq, const char *word, int *numWords) {
    int index = findWord(wordFreq, word, *numWords);
    if (index >= 0) {
        wordFreq[index].count++;
    } else {
        strncpy(wordFreq[*numWords].word, word, MAX_WORD_LENGTH);
        wordFreq[*numWords].count = 1;
        (*numWords)++;
    }
}

void processInput(FILE *file, WordFrequency *wordFreq, int *numWords) {
    char buffer[MAX_WORD_LENGTH];
    
    while (fscanf(file, "%49s", buffer) == 1) {
        addWord(wordFreq, buffer, numWords);
    }
}

void printWordFrequencies(const WordFrequency *wordFreq, int numWords) {
    printf("Word Frequency Count:\n");
    for (int i = 0; i < numWords; ++i) {
        printf("%s: %d\n", wordFreq[i].word, wordFreq[i].count);
    }
}

int compare(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return wordB->count - wordA->count; // descending order
}

void sortWordFrequencies(WordFrequency *wordFreq, int numWords) {
    qsort(wordFreq, numWords, sizeof(WordFrequency), compare);
}

int main(int argc, char *argv[]) {
    // Ensure proper usage 
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    WordFrequency wordFreq[MAX_WORDS];
    int numWords = 0;

    initializeWordFrequency(wordFreq);
    processInput(file, wordFreq, &numWords);
    fclose(file);

    sortWordFrequencies(wordFreq, numWords);
    printWordFrequencies(wordFreq, numWords);

    return EXIT_SUCCESS;
}