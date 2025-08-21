//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024
#define FILE_NAME "input.txt"

void readFile(FILE *file);
void processLine(char *line);
void writeToFile(FILE *file, char *line);

int main(int argc, char **argv) {
    FILE *inputFile = NULL;
    FILE *outputFile = NULL;
    char line[MAX_LINE] = {0};

    inputFile = fopen(FILE_NAME, "r");
    if (inputFile == NULL) {
        perror("Error opening input file.\n");
        exit(EXIT_FAILURE);
    }

    outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        perror("Error opening output file.\n");
        fclose(inputFile);
        exit(EXIT_FAILURE);
    }

    while (fgets(line, MAX_LINE, inputFile) != NULL) {
        processLine(line);
        writeToFile(outputFile, line);
    }

    fclose(inputFile);
    fclose(outputFile);

    return EXIT_SUCCESS;
}

void readFile(FILE *file) {
    char ch;
    while ((ch = fgetc(file)) != EOF) {
        putchar(ch);
    }
}

void processLine(char *line) {
    int len = strlen(line);
    int i;

    for (i = 0; i < len; i++) {
        if (line[i] >= 'A' && line[i] <= 'Z') {
            line[i] += 32;
        }
    }
}

void writeToFile(FILE *file, char *line) {
    int len = strlen(line);
    fwrite(line, len, 1, file);
    fputs("\n", file);
}