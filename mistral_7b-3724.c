//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main() {
    FILE *inputFile, *curiousFile, *boringFile;
    char line[MAX_LINE_LENGTH];
    int curiousCount = 0;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        perror("Error opening input file");
        return 1;
    }

    curiousFile = fopen("output.txt", "w");
    if (curiousFile == NULL) {
        perror("Error opening output file");
        fclose(inputFile);
        return 1;
    }

    boringFile = fopen("boring.txt", "w");
    if (boringFile == NULL) {
        perror("Error opening boring file");
        fclose(curiousFile);
        fclose(inputFile);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, inputFile)) {
        size_t position = strstr(line, "curious") - line;
        if (position != NULL) {
            fprintf(curiousFile, "%sCurious monkey found!%s", line, line + position);
            curiousCount++;
        } else {
            fprintf(boringFile, "%sBoring line found!%s", line, line);
        }
    }

    fclose(curiousFile);
    fclose(boringFile);
    fclose(inputFile);

    printf("Curious monkey found %d times!\n", curiousCount);

    return 0;
}