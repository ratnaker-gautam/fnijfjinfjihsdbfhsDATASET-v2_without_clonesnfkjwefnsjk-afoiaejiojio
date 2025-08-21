//Falcon-180B DATASET v1.0 Category: Text processing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void printWords(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[100];
    int numWords = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v.,!?;:\"'");

        while (token!= NULL) {
            strcpy(word, token);

            WordCount *wordFound = NULL;

            for (int i = 0; i < numWords; i++) {
                if (strcmp(wordCounts[i].word, word) == 0) {
                    wordCounts[i].count++;
                    wordFound = &wordCounts[i];
                    break;
                }
            }

            if (wordFound == NULL) {
                if (numWords >= 100) {
                    printf("Error: Too many unique words.\n");
                    exit(1);
                }

                strcpy(wordCounts[numWords].word, word);
                wordCounts[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, " \t\n\r\f\v.,!?;:\"'");
        }
    }

    fclose(file);

    printWords(wordCounts, numWords);

    return 0;
}