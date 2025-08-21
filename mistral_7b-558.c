//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define HIEROGLYPHIC_SIZE 11

typedef struct {
    char original;
    char hieroglyphic;
} HieroglyphicMapping;

HieroglyphicMapping hieroglyphics[26] = {
    {'A', '⺉'}, {'B', '⺇'}, {'C', '⺊'}, {'D', '⺏'}, {'E', '⺇'}, {'F', '⺏'},
    {'G', '⺍'}, {'H', '⺏'}, {'I', '⺍'}, {'J', '⺏'}, {'K', '⺏'}, {'L', '⺏'},
    {'M', '⺏'}, {'N', '⺍'}, {'O', '⺏'}, {'P', '⺏'}, {'Q', '⺏'}, {'R', '⺏'},
    {'S', '⺏'}, {'T', '⺏'}, {'U', '⺏'}, {'V', '⺏'}, {'W', '⺏'}, {'X', '⺏'},
    {'Y', '⺏'}, {'Z', '⺏'}, {' ', '⺈'}
};

void readFile(FILE *inputFile, FILE *outputFile) {
    char line[1024];
    char lineHieroglyphic[1024];

    while (fgets(line, sizeof(line), inputFile)) {
        for (int i = 0; i < strlen(line); i++) {
            char currentChar = line[i];
            if (isalpha(currentChar)) {
                int index = currentChar - 'A';
                lineHieroglyphic[i] = hieroglyphics[index].hieroglyphic;
            } else {
                lineHieroglyphic[i] = currentChar;
            }
        }
        lineHieroglyphic[strlen(line)] = '\n';
        fwrite(lineHieroglyphic, sizeof(char), strlen(lineHieroglyphic), outputFile);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <inputFile> <outputFile>\n", argv[0]);
        return 1;
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        perror("Error opening input file");
        return 1;
    }

    FILE *outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        perror("Error opening output file");
        fclose(inputFile);
        return 1;
    }

    readFile(inputFile, outputFile);

    fclose(inputFile);
    fclose(outputFile);

    printf("Conversion completed successfully!\n");

    return 0;
}