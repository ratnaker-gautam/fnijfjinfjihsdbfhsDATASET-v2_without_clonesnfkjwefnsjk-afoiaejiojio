//Falcon-180B DATASET v1.0 Category: File handling ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordCount;

void readFile(FILE *file, char *line, int maxLength) {
    int ch = fgetc(file);
    int len = 0;

    while (ch!= EOF && ch!= '\n' && len < maxLength - 1) {
        if (isspace(ch)) {
            line[len] = '\0';
            len = 0;
        } else {
            line[len++] = ch;
        }
        ch = fgetc(file);
    }

    if (len > 0) {
        line[len] = '\0';
    }
}

void countWords(char *line, WordCount *wordCounts, int numWords) {
    char *word = strtok(line, " ");

    while (word!= NULL && numWords > 0) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(wordCounts[i].word, word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }

        if (i == numWords) {
            if (numWords >= MAX_WORD_LENGTH) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }

            wordCounts[numWords].word = strdup(word);
            wordCounts[numWords].count = 1;
            numWords++;
        }

        word = strtok(NULL, " ");
    }
}

void displayWordCounts(WordCount *wordCounts, int numWords) {
    printf("Word Counts:\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[MAX_WORD_LENGTH];
    int numWords = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        readFile(file, line, MAX_LINE_LENGTH);
        countWords(line, wordCounts, numWords);
    }

    fclose(file);
    displayWordCounts(wordCounts, numWords);

    return 0;
}