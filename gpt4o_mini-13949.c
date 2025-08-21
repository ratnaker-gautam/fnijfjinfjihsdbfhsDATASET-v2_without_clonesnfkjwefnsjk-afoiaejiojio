//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordCount;

// Function prototypes
void processFile(const char *filename, WordCount *wordCounts, int *wordCountSize);
void normalizeWord(char *word);
int findWord(WordCount *words, int size, const char *word);
void printWordCounts(WordCount *wordCounts, int size);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    WordCount wordCounts[MAX_WORDS];
    int wordCountSize = 0;

    processFile(argv[1], wordCounts, &wordCountSize);
    printWordCounts(wordCounts, wordCountSize);

    return EXIT_SUCCESS;
}

void processFile(const char *filename, WordCount *wordCounts, int *wordCountSize) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", word) == 1) {
        normalizeWord(word);
        if (strlen(word) > 0) {
            int index = findWord(wordCounts, *wordCountSize, word);
            if (index != -1) {
                wordCounts[index].frequency++;
            } else {
                strncpy(wordCounts[*wordCountSize].word, word, MAX_WORD_LENGTH);
                wordCounts[*wordCountSize].frequency = 1;
                (*wordCountSize)++;
            }
        }
    }

    fclose(file);
}

void normalizeWord(char *word) {
    char *p = word;
    while (*p) {
        *p = tolower((unsigned char)*p);
        if (!isalnum((unsigned char)*p)) {
            *p = '\0';
            break;
        }
        p++;
    }
}

int findWord(WordCount *words, int size, const char *word) {
    for (int i = 0; i < size; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void printWordCounts(WordCount *wordCounts, int size) {
    printf("Word Frequency Count:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].frequency);
    }
}