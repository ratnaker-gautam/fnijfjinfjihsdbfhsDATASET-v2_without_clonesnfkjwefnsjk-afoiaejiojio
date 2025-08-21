//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_FILE_LINE_LEN 1024
#define WORD_DELIMITER_CHARS " \t\r\n\f\v.,;:!?()[]{}\"'<>"

// Function to count the number of words in a given string
int countWords(char *str) {
    int count = 0;
    int inWord = 0;
    int i = 0;
    while (str[i]) {
        if (strchr(WORD_DELIMITER_CHARS, str[i])) {
            inWord = 0;
        } else if (!inWord) {
            inWord = 1;
            count++;
        }
        i++;
    }
    return count;
}

// Function to read a file and count the number of words
int countWordsInFile(FILE *fp, char *filename) {
    char line[MAX_FILE_LINE_LEN];
    int totalWords = 0;
    while (fgets(line, MAX_FILE_LINE_LEN, fp)) {
        int wordsInLine = countWords(line);
        totalWords += wordsInLine;
    }
    return totalWords;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }
    int numWords = countWordsInFile(fp, argv[1]);
    printf("Total number of words in %s: %d\n", argv[1], numWords);
    fclose(fp);
    return 0;
}