//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isWordChar(char c) {
    return isalpha(c) || c == '\'';
}

void addWord(WordCount *wordCounts, int *wordCountSize, const char *word) {
    for (int i = 0; i < *wordCountSize; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }
    strcpy(wordCounts[*wordCountSize].word, word);
    wordCounts[*wordCountSize].count = 1;
    (*wordCountSize)++;
}

void printWordCounts(const WordCount *wordCounts, int wordCountSize) {
    printf("\nWord Frequency Count:\n");
    for (int i = 0; i < wordCountSize; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

void readFileAndCountWords(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }
    
    WordCount wordCounts[MAX_WORDS];
    int wordCountSize = 0;
    char word[MAX_WORD_SIZE];
    int index = 0;

    char ch;
    while ((ch = fgetc(file)) != EOF) {
        if (isWordChar(ch)) {
            word[index++] = ch;
        } else {
            if (index > 0) {
                word[index] = '\0';
                toLowerCase(word);
                addWord(wordCounts, &wordCountSize, word);
                index = 0;
            }
        }
    }
    
    // Check if the last word was read
    if (index > 0) {
        word[index] = '\0';
        toLowerCase(word);
        addWord(wordCounts, &wordCountSize, word);
    }
    
    fclose(file);
    printWordCounts(wordCounts, wordCountSize);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    readFileAndCountWords(argv[1]);
    
    return EXIT_SUCCESS;
}