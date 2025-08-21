//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Struct to hold each unique word and its count
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function prototypes
void loadWordsFromFile(const char *filename, WordCount words[], int *totalWords);
void convertToLower(char *str);
int compareWordCount(const void *a, const void *b);
void printWordCounts(const WordCount words[], int totalWords);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    WordCount words[MAX_WORDS];
    int totalWords = 0;

    loadWordsFromFile(argv[1], words, &totalWords);
    qsort(words, totalWords, sizeof(WordCount), compareWordCount);
    printWordCounts(words, totalWords);

    return EXIT_SUCCESS;
}

// Function to load words from file and count their occurrences
void loadWordsFromFile(const char *filename, WordCount words[], int *totalWords) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", buffer) == 1) {
        convertToLower(buffer);
        int found = 0;

        for (int i = 0; i < *totalWords; i++) {
            if (strcmp(words[i].word, buffer) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        if (!found && *totalWords < MAX_WORDS) {
            strcpy(words[*totalWords].word, buffer);
            words[*totalWords].count = 1;
            (*totalWords)++;
        }
    }

    fclose(file);
}

// Function to convert a string to lowercase
void convertToLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Comparison function for qsort
int compareWordCount(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return wc2->count - wc1->count; // Sort in descending order
}

// Function to print the word counts
void printWordCounts(const WordCount words[], int totalWords) {
    printf("%-20s %s\n", "Word", "Count");
    printf("-------------------- -------\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%-20s %d\n", words[i].word, words[i].count);
    }
}