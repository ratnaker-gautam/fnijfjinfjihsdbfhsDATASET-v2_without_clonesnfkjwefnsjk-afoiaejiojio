//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWordCounts(WordCount wordCounts[], int *size) {
    *size = 0;
}

int findWord(WordCount wordCounts[], int size, const char *word) {
    for (int i = 0; i < size; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addWord(WordCount wordCounts[], int *size, const char *word) {
    int index = findWord(wordCounts, *size, word);
    if (index != -1) {
        wordCounts[index].count++;
    } else {
        strcpy(wordCounts[*size].word, word);
        wordCounts[*size].count = 1;
        (*size)++;
    }
}

void processLine(const char *line, WordCount wordCounts[], int *size) {
    char buffer[MAX_WORD_LENGTH];
    int index = 0;

    for (int i = 0; line[i] != '\0'; i++) {
        if (isalpha(line[i])) {
            buffer[index++] = tolower(line[i]);
        } else if (index > 0) {
            buffer[index] = '\0';
            addWord(wordCounts, size, buffer);
            index = 0;
        }
    }
    
    if (index > 0) {
        buffer[index] = '\0';
        addWord(wordCounts, size, buffer);
    }
}

void printWordCounts(WordCount wordCounts[], int size) {
    printf("\nWord Count:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

void sortWordCounts(WordCount wordCounts[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (wordCounts[i].count < wordCounts[j].count) {
                WordCount temp = wordCounts[i];
                wordCounts[i] = wordCounts[j];
                wordCounts[j] = temp;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    WordCount wordCounts[MAX_WORDS];
    int size;
    initializeWordCounts(wordCounts, &size);
    
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        processLine(line, wordCounts, &size);
    }
    
    fclose(file);

    sortWordCounts(wordCounts, size);
    printWordCounts(wordCounts, size);

    return 0;
}