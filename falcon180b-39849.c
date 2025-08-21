//Falcon-180B DATASET v1.0 Category: Memory management ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_SIZE 100
#define MAX_WORDS 100

typedef struct {
    char *word;
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    char line[MAX_LINE_SIZE];
    int numWords = 0;
    WordCount *wordCounts = NULL;
    time_t startTime, endTime;
    double elapsedTime;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    time(&startTime);

    while (fgets(line, MAX_LINE_SIZE, inputFile)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            numWords++;
            WordCount *newWordCount = realloc(wordCounts, sizeof(WordCount) * numWords);
            if (newWordCount == NULL) {
                printf("Error reallocating memory.\n");
                return 1;
            }
            wordCounts = newWordCount;
            char *newWord = malloc(strlen(token) + 1);
            if (newWord == NULL) {
                printf("Error allocating memory.\n");
                return 1;
            }
            strcpy(newWord, token);
            wordCounts[numWords - 1].word = newWord;
            wordCounts[numWords - 1].count = 1;
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    time(&endTime);
    elapsedTime = difftime(endTime, startTime);

    printf("Total number of words: %d\n", numWords);
    printf("Elapsed time: %.2lf seconds\n", elapsedTime);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    free(wordCounts);
    fclose(inputFile);

    return 0;
}