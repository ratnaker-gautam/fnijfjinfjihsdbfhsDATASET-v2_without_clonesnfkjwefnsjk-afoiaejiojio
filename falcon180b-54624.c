//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char inputLine[1000];
    char *inputWord;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(inputLine, sizeof(inputLine), inputFile)!= NULL) {
        // Remove newline character from input line
        inputLine[strcspn(inputLine, "\n")] = '\0';

        // Convert input line to lowercase
        for (i = 0; inputLine[i]!= '\0'; i++) {
            inputLine[i] = tolower(inputLine[i]);
        }

        // Tokenize input line into words
        inputWord = strtok(inputLine, " ");
        while (inputWord!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            int wordLength = strlen(inputWord);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Word length exceeds maximum limit.\n");
                break;
            }

            strcpy(wordCounts[numWords].word, inputWord);
            wordCounts[numWords].count = 1;
            numWords++;

            inputWord = strtok(NULL, " ");
        }
    }

    fclose(inputFile);

    // Sort words by alphabetical order
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    // Print word counts
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}