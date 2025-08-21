//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

// Function prototypes
int count_words(char *line);
int count_chars(char *line);
int count_lines(FILE *fp);

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int total_words = 0;
    int total_chars = 0;
    int total_lines = 0;

    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        total_lines++;
        total_words += count_words(line);
        total_chars += count_chars(line);
    }

    printf("Total lines: %d\n", total_lines);
    printf("Total words: %d\n", total_words);
    printf("Total characters: %d\n", total_chars);

    fclose(fp);
    return 0;
}

int count_words(char *line) {
    int count = 0;
    char *token;

    token = strtok(line, " \t\n\r\f\v");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, " \t\n\r\f\v");
    }

    return count;
}

int count_chars(char *line) {
    int count = 0;

    while (*line!= '\0') {
        if (isalnum(*line)) {
            count++;
        }
        line++;
    }

    return count;
}

int count_lines(FILE *fp) {
    char line[MAX_LINE_LENGTH];
    int count = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (line[strlen(line) - 1] == '\n') {
            count++;
        }
    }

    return count;
}