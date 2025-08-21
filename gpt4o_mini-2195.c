//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordEntry;

void toLowerCase(char *str) {
    while (*str) {
        *str = tolower((unsigned char) *str);
        str++;
    }
}

int findWord(WordEntry words[], int wordCount, const char *targetWord) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(words[i].word, targetWord) == 0) {
            return i;
        }
    }
    return -1;
}

void addWord(WordEntry words[], int *wordCount, const char *newWord) {
    int index = findWord(words, *wordCount, newWord);
    if (index != -1) {
        words[index].count++;
    } else {
        strcpy(words[*wordCount].word, newWord);
        words[*wordCount].count = 1;
        (*wordCount)++;
    }
}

void processLine(char *line, WordEntry words[], int *wordCount) {
    char *token = strtok(line, " \n");
    while (token != NULL) {
        toLowerCase(token);
        if (isalpha(token[0])) {
            addWord(words, wordCount, token);
        }
        token = strtok(NULL, " \n");
    }
}

void printWordFrequencies(const WordEntry words[], int wordCount) {
    printf("\n--- Word Frequency Report ---\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
    printf("------------------------------\n");
}

void handleFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    WordEntry words[MAX_WORD_COUNT];
    int wordCount = 0;

    while (fgets(line, sizeof(line), file)) {
        processLine(line, words, &wordCount);
    }

    fclose(file);
    printWordFrequencies(words, wordCount);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *filename = argv[1];
    handleFile(filename);

    return EXIT_SUCCESS;
}