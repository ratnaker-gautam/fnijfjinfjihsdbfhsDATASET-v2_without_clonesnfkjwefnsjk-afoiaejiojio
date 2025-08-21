//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILENAME_LEN 256
#define MAX_WORD_LEN 100
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

// Function prototypes
void toLowercase(char *str);
int isValidCharacter(char c);
void countWords(const char *filename, WordCount *wordCounts, int *wordCountSize);
void displayCounts(WordCount *wordCounts, int wordCountSize);
void sortWordCounts(WordCount *wordCounts, int wordCountSize);
void addWord(WordCount *wordCounts, int *wordCountSize, const char *word);

int main() {
    char filename[MAX_FILENAME_LEN];
    WordCount wordCounts[MAX_WORDS];
    int wordCountSize = 0;

    printf("Welcome to the C Word Count Tool!\n");
    printf("Please enter the filename to process: ");
    fgets(filename, MAX_FILENAME_LEN, stdin);
    filename[strcspn(filename, "\n")] = 0; // Remove newline character

    countWords(filename, wordCounts, &wordCountSize);

    sortWordCounts(wordCounts, wordCountSize);
    
    displayCounts(wordCounts, wordCountSize);

    return 0;
}

void countWords(const char *filename, WordCount *wordCounts, int *wordCountSize) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Cannot open file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LEN];
    while (fscanf(file, "%99s", word) == 1) {
        toLowercase(word);
        addWord(wordCounts, wordCountSize, word);
    }

    fclose(file);
}

void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int isValidCharacter(char c) {
    return isalpha(c) || c == '\'' || c == '-';
}

void addWord(WordCount *wordCounts, int *wordCountSize, const char *word) {
    for (int i = 0; i < *wordCountSize; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }
    strncpy(wordCounts[*wordCountSize].word, word, MAX_WORD_LEN);
    wordCounts[*wordCountSize].count = 1;
    (*wordCountSize)++;
}

void sortWordCounts(WordCount *wordCounts, int wordCountSize) {
    for (int i = 0; i < wordCountSize - 1; i++) {
        for (int j = 0; j < wordCountSize - i - 1; j++) {
            if (wordCounts[j].count < wordCounts[j + 1].count) {
                WordCount temp = wordCounts[j];
                wordCounts[j] = wordCounts[j + 1];
                wordCounts[j + 1] = temp;
            }
        }
    }
}

void displayCounts(WordCount *wordCounts, int wordCountSize) {
    printf("\nWord Count Results:\n");
    printf("----------------------\n");
    for (int i = 0; i < wordCountSize; i++) {
        printf("%-15s : %d\n", wordCounts[i].word, wordCounts[i].count);
    }
    printf("----------------------\n");
    printf("Total unique words: %d\n", wordCountSize);
}