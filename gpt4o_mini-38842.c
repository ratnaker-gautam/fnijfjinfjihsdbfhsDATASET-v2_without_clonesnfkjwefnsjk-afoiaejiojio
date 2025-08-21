//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int findWordIndex(WordFrequency wordList[], int size, const char *word) {
    for (int i = 0; i < size; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addWord(WordFrequency wordList[], int *size, const char *word) {
    int index = findWordIndex(wordList, *size, word);
    if (index != -1) {
        wordList[index].count++;
    } else {
        strcpy(wordList[*size].word, word);
        wordList[*size].count = 1;
        (*size)++;
    }
}

void printWordFrequencies(const WordFrequency wordList[], int size) {
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

void readFileAndCountWords(const char *filename, WordFrequency wordList[], int *size) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", word) == 1) {
        toLowerCase(word);
        addWord(wordList, size, word);
    }

    fclose(file);
}

void sortWordFrequencies(WordFrequency wordList[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (wordList[i].count < wordList[j].count) {
                WordFrequency temp = wordList[i];
                wordList[i] = wordList[j];
                wordList[j] = temp;
            }
        }
    }
}

void freeWordFrequencies(WordFrequency wordList[]) {
    // Although not strictly necessary in this simple implementation,
    // if we used dynamic memory allocation, we would free it here.
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    WordFrequency wordList[MAX_WORDS];
    int size = 0;

    readFileAndCountWords(argv[1], wordList, &size);
    sortWordFrequencies(wordList, size);
    printWordFrequencies(wordList, size);
    freeWordFrequencies(wordList);

    return EXIT_SUCCESS;
}