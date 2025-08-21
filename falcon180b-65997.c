//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordCountA = (WordCount*)a;
    WordCount *wordCountB = (WordCount*)b;

    return strcmp(wordCountA->word, wordCountB->word);
}

int main() {
    FILE *inputFile;
    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;
    int numWords = 0;
    WordCount wordCounts[MAX_WORD_LENGTH];

    // Initialize all word counts to zero
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        wordCounts[i].count = 0;
    }

    // Open input file
    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read in lines and count words
    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        lineNumber++;
        char *word = strtok(line, " ");
        while (word!= NULL) {
            int wordLength = strlen(word);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Error: Word \"%s\" is too long.\n", word);
                exit(1);
            }
            int wordIndex = hash(word, MAX_WORD_LENGTH);
            wordCounts[wordIndex].count++;
            numWords++;
            word = strtok(NULL, " ");
        }
    }

    // Close input file
    fclose(inputFile);

    // Sort words by count
    qsort(wordCounts, MAX_WORD_LENGTH, sizeof(WordCount), compareWords);

    // Print word counts
    printf("Line number %d has %d words.\n", lineNumber, numWords);
    printf("Word\tCount\n");
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }

    return 0;
}

int hash(char *word, int max) {
    int hash = 0;
    for (int i = 0; i < strlen(word); i++) {
        hash += word[i];
    }
    return hash % max;
}