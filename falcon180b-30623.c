//Falcon-180B DATASET v1.0 Category: Text processing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

// Function to count the number of words in a line
int countWords(char *line) {
    int count = 0;
    char *word = strtok(line, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to count the number of lines in a file
int countLines(FILE *file) {
    int count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count++;
    }
    return count;
}

// Function to print a line with a given prefix
void printLine(char *prefix, char *line) {
    printf("%s: %s\n", prefix, line);
}

// Function to print the statistics of the file
void printStats(char *filename, int numLines, int numWords) {
    printf("Statistics for %s:\n", filename);
    printf("Number of lines: %d\n", numLines);
    printf("Number of words: %d\n", numWords);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        return 1;
    }

    int numLines = countLines(file);
    int numWords = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        numWords += countWords(line);
    }

    printStats(filename, numLines, numWords);

    fclose(file);
    return 0;
}