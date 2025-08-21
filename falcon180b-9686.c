//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINES 10000

// Data structure to store words and their counts
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function to compare words in alphabetical order
int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

// Function to count the words in a line
int countWords(char *line, WordCount *wordCounts, int numWords) {
    char *word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == numWords) {
            if (numWords >= MAX_WORD_LENGTH) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }
            strncpy(wordCounts[numWords].word, word, MAX_WORD_LENGTH - 1);
            wordCounts[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
            wordCounts[numWords].count = 1;
            numWords++;
        }
        word = strtok(NULL, ",.?!;:");
    }
    return numWords;
}

// Function to print the word counts in alphabetical order
void printWordCounts(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[1024];
    WordCount wordCounts[MAX_WORD_LENGTH];
    int numWords = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        int newNumWords = countWords(line, wordCounts, numWords);
        if (newNumWords > numWords) {
            numWords = newNumWords;
        }
    }

    fclose(file);

    printWordCounts(wordCounts, numWords);

    return 0;
}