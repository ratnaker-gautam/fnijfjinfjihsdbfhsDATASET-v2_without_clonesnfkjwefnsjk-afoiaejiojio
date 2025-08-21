//Falcon-180B DATASET v1.0 Category: Text processing ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *inputFile;
    char line[1000];
    char *token;
    int lineCount = 1;
    int totalWords = 0;
    WordCount words[MAX_WORDS];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        totalWords += countWords(line);
        if (totalWords > MAX_WORD_LENGTH) {
            printf("Error: Input file is too large.\n");
            fclose(inputFile);
            return 1;
        }
    }

    fclose(inputFile);

    qsort(words, totalWords, sizeof(WordCount), compareWords);

    printf("Word Count:\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}

int countWords(char *line) {
    int count = 1;
    char *token = strtok(line, " \t\n\r\f\v,.!?;:");

    while (token!= NULL) {
        count++;
        token = strtok(NULL, " \t\n\r\f\v,.!?;:");
    }

    return count;
}