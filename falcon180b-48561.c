//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100 // Maximum length of a word
#define MAX_LINE_LENGTH 1000 // Maximum length of a line
#define MAX_NUM_WORDS 10000 // Maximum number of words in the input file
#define MAX_NUM_LINES 10000 // Maximum number of lines in the input file

// Function to count the number of words in a line
int countWordsInLine(char *line) {
    int numWords = 0;
    char *word = strtok(line, " \t\r\n\f\v\a\b\0");
    while (word!= NULL) {
        numWords++;
        word = strtok(NULL, " \t\r\n\f\v\a\b\0");
    }
    return numWords;
}

// Function to count the number of lines in a file
int countLinesInFile(FILE *fp) {
    int numLines = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        numLines++;
    }
    return numLines;
}

// Function to count the number of words in a file
int countWordsInFile(FILE *fp) {
    int numWords = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        numWords += countWordsInLine(line);
    }
    return numWords;
}

// Function to print the word count statistics
void printStats(int numWords, int numLines) {
    printf("Total number of words: %d\n", numWords);
    printf("Average number of words per line: %d\n", numWords / numLines);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        exit(1);
    }

    int numWords = countWordsInFile(fp);
    int numLines = countLinesInFile(fp);

    fclose(fp);

    printStats(numWords, numLines);

    return 0;
}