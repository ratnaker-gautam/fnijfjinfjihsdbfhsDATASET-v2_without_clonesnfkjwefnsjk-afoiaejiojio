//MISTRAL-7B DATASET v1.0 Category: File Synchronizer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 1024

void readFile(const char *filename, char lines[][MAX_LINE_LENGTH], int *numLines);
int compareLines(const char *line1, const char *line2);

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s file1 file2\n", argv[0]);
        return 1;
    }

    char file1Lines[MAX_NUM_LINES][MAX_LINE_LENGTH];
    int numLines1 = 0;
    readFile(argv[1], file1Lines, &numLines1);

    char file2Lines[MAX_NUM_LINES][MAX_LINE_LENGTH];
    int numLines2 = 0;
    readFile(argv[2], file2Lines, &numLines2);

    if (numLines1 != numLines2) {
        printf("Error: Number of lines in files does not match.\n");
        return 1;
    }

    for (int i = 0; i < numLines1; i++) {
        int isEqual = compareLines(file1Lines[i], file2Lines[i]);
        if (!isEqual) {
            printf("Difference at line %d:\n", i + 1);
            printf("File1: %s\n", file1Lines[i]);
            printf("File2: %s\n", file2Lines[i]);
        }
    }

    return 0;
}

void readFile(const char *filename, char lines[][MAX_LINE_LENGTH], int *numLines) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        strcpy(lines[lineNumber], line);
        lineNumber++;
        if (lineNumber >= MAX_NUM_LINES) {
            printf("Error: File has too many lines.\n");
            exit(1);
        }
    }

    fclose(file);

    *numLines = lineNumber;
}

int compareLines(const char *line1, const char *line2) {
    size_t length1 = strlen(line1);
    size_t length2 = strlen(line2);

    if (length1 != length2) {
        return 0;
    }

    for (size_t i = 0; i < length1; i++) {
        if (line1[i] != line2[i]) {
            return 0;
        }
    }

    return 1;
}