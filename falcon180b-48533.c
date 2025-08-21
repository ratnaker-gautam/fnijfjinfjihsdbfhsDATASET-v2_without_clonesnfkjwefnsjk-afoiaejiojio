//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100

// Function to count the number of words in a line
int countWords(char *line) {
    int count = 0;
    char *ptr = strtok(line, " ");
    while (ptr!= NULL) {
        count++;
        ptr = strtok(NULL, " ");
    }
    return count;
}

// Function to count the number of lines in a file
int countLines(FILE *fp) {
    int count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        count++;
    }
    return count;
}

// Function to count the number of words in a file
int countWordsInFile(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }
    int count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        count += countWords(line);
    }
    fclose(fp);
    return count;
}

// Function to print the word count
void printWordCount(int count) {
    printf("Total words: %d\n", count);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }
    int count = countWordsInFile(argv[1]);
    printWordCount(count);
    return 0;
}