//Falcon-180B DATASET v1.0 Category: File handling ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NUM_LINES 1000

typedef struct {
    char line[MAX_LINE_LENGTH];
    int lineNumber;
} line_t;

void read_file(FILE* file, line_t* lines, int* numLines) {
    int lineNumber = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (lineNumber >= MAX_NUM_LINES) {
            printf("Error: file contains more than %d lines.\n", MAX_NUM_LINES);
            exit(1);
        }
        strcpy(lines[lineNumber].line, line);
        lines[lineNumber].lineNumber = lineNumber + 1;
        lineNumber++;
        (*numLines)++;
    }
}

void write_file(FILE* file, line_t* lines, int numLines) {
    for (int i = 0; i < numLines; i++) {
        fprintf(file, "%d: %s\n", lines[i].lineNumber, lines[i].line);
    }
}

void sort_lines(line_t* lines, int numLines) {
    for (int i = 0; i < numLines - 1; i++) {
        for (int j = i + 1; j < numLines; j++) {
            if (strcmp(lines[i].line, lines[j].line) > 0) {
                line_t temp = lines[i];
                lines[i] = lines[j];
                lines[j] = temp;
            }
        }
    }
}

int main(int argc, char** argv) {
    if (argc < 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }
    FILE* inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }
    FILE* outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        printf("Error: could not open output file.\n");
        fclose(inputFile);
        return 1;
    }
    line_t lines[MAX_NUM_LINES];
    int numLines = 0;
    read_file(inputFile, lines, &numLines);
    sort_lines(lines, numLines);
    write_file(outputFile, lines, numLines);
    fclose(inputFile);
    fclose(outputFile);
    return 0;
}