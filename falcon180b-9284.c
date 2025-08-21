//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LINE_NUMBER 1000000

// Function to count the number of words in a line
int countWords(char* line) {
    int count = 0;
    char* word = strtok(line, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to compare two lines based on their word count
int compareLines(const void* a, const void* b) {
    char* lineA = *(char**)a;
    char* lineB = *(char**)b;
    int wordCountA = countWords(lineA);
    int wordCountB = countWords(lineB);
    if (wordCountA > wordCountB) {
        return -1;
    } else if (wordCountA < wordCountB) {
        return 1;
    } else {
        return 0;
    }
}

// Main function to read input file, sort lines based on word count, and write output file
int main(int argc, char** argv) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE* inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE* outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(inputFile);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char* lines[MAX_LINE_NUMBER];
    int lineCount = 0;

    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        if (lineCount >= MAX_LINE_NUMBER) {
            printf("Error: Input file is too large.\n");
            fclose(inputFile);
            fclose(outputFile);
            return 1;
        }
        lines[lineCount] = strdup(line);
        lineCount++;
    }

    qsort(lines, lineCount, sizeof(char*), compareLines);

    for (int i = 0; i < lineCount; i++) {
        fprintf(outputFile, "%s\n", lines[i]);
    }

    fclose(inputFile);
    fclose(outputFile);
    return 0;
}