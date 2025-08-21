//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATTERN_LENGTH 1000
#define MAX_PATTERN_COUNT 100

typedef struct {
    char *pattern;
    int count;
} Pattern;

Pattern patterns[MAX_PATTERN_COUNT];
int patternCount = 0;

void addPattern(char *pattern) {
    if (patternCount >= MAX_PATTERN_COUNT) {
        printf("Error: Too many patterns\n");
        exit(1);
    }

    int length = strlen(pattern);
    if (length > MAX_PATTERN_LENGTH) {
        printf("Error: Pattern too long\n");
        exit(1);
    }

    patterns[patternCount].pattern = malloc(length + 1);
    strcpy(patterns[patternCount].pattern, pattern);
    patterns[patternCount].count = 0;
    patternCount++;
}

void printPatterns(FILE *file) {
    for (int i = 0; i < patternCount; i++) {
        fprintf(file, "%s: %d\n", patterns[i].pattern, patterns[i].count);
    }
}

void countPatterns(char *text) {
    for (int i = 0; i < patternCount; i++) {
        char *pattern = patterns[i].pattern;
        int count = 0;

        while ((text = strstr(text, pattern))!= NULL) {
            count++;
            text += strlen(pattern);
        }

        patterns[i].count = count;
    }
}

int main() {
    addPattern("cat");
    addPattern("dog");
    addPattern("the");

    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file\n");
        exit(1);
    }

    char *text = NULL;
    size_t textSize = 0;

    while ((getline(&text, &textSize, inputFile))!= -1) {
        countPatterns(text);
    }

    fclose(inputFile);

    FILE *outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        printf("Error: Could not open output file\n");
        exit(1);
    }

    printPatterns(outputFile);

    fclose(outputFile);

    return 0;
}