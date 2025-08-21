//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isValidChar(char c) {
    return isalpha(c) || (c == '\'') || (c == '-');
}

void processWord(char *word, WordCount *wordCounts, int *wordCountSize) {
    // Check if the word exists in the array
    for (int i = 0; i < *wordCountSize; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }

    // If the word does not exist, add it to the array
    strncpy(wordCounts[*wordCountSize].word, word, MAX_WORD_LEN);
    wordCounts[*wordCountSize].count = 1;
    (*wordCountSize)++;
}

void countWordFrequencies(FILE *file, WordCount *wordCounts, int *wordCountSize) {
    char buffer[1024];
    char word[MAX_WORD_LEN];
    int index = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        for (int i = 0; buffer[i]; i++) {
            if (isValidChar(buffer[i])) {
                word[index++] = buffer[i];
            } else {
                if (index > 0) {
                    word[index] = '\0';
                    toLowerCase(word);
                    processWord(word, wordCounts, wordCountSize);
                    index = 0; // Reset index for the next word
                }
            }
        }
        // Handle any word that might be at the end of the buffer
        if (index > 0) {
            word[index] = '\0';
            toLowerCase(word);
            processWord(word, wordCounts, wordCountSize);
        }
        index = 0; // Reset index for the next line
    }
}

void sortWordCounts(WordCount *wordCounts, int wordCountSize) {
    for (int i = 0; i < wordCountSize - 1; i++) {
        for (int j = i + 1; j < wordCountSize; j++) {
            if (wordCounts[i].count < wordCounts[j].count) {
                WordCount temp = wordCounts[i];
                wordCounts[i] = wordCounts[j];
                wordCounts[j] = temp;
            }
        }
    }
}

void printWordCounts(WordCount *wordCounts, int wordCountSize) {
    printf("\nWord Frequency Count:\n");
    for (int i = 0; i < wordCountSize; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    WordCount wordCounts[MAX_WORDS];
    int wordCountSize = 0;

    countWordFrequencies(file, wordCounts, &wordCountSize);
    fclose(file);

    sortWordCounts(wordCounts, wordCountSize);
    printWordCounts(wordCounts, wordCountSize);

    return 0;
}