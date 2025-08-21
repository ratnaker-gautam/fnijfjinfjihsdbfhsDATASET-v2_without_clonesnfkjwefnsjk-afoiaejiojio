//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 100

// Function prototypes
void countWords(FILE *fp, int *wordCount, int *lineCount);
void processLine(char *line, int *wordCount, int *lineCount);

int main(int argc, char *argv[]) {
    FILE *fp;
    int wordCount = 0, lineCount = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file '%s'\n", argv[1]);
        return 1;
    }

    countWords(fp, &wordCount, &lineCount);

    printf("Total words: %d\n", wordCount);
    printf("Total lines: %d\n", lineCount);

    fclose(fp);
    return 0;
}

void countWords(FILE *fp, int *wordCount, int *lineCount) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        (*lineCount)++;
        processLine(line, wordCount, lineCount);
    }
}

void processLine(char *line, int *wordCount, int *lineCount) {
    char *token;
    int wordLength = 0;

    while ((token = strtok(line, " \t\n\r\f\v"))!= NULL) {
        if (wordLength == MAX_WORD_LENGTH) {
            printf("Error: Word too long\n");
            exit(1);
        }
        if (isalpha(token[0])) {
            strncpy(line + wordLength, token, MAX_WORD_LENGTH - wordLength);
            wordLength += strlen(token);
        } else {
            printf("Error: Invalid character '%c'\n", token[0]);
            exit(1);
        }
    }

    (*wordCount)++;
}