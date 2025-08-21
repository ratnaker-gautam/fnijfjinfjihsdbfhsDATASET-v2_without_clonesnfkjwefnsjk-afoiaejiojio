//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void countTextProperties(const char *filename, int *lineCount, int *wordCount, int *charCount) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    *lineCount = *wordCount = *charCount = 0;

    while (fgets(line, sizeof(line), file)) {
        (*lineCount)++;
        // Count characters
        *charCount += strlen(line);

        // Count words
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            (*wordCount)++;
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
}

void displayResults(int lineCount, int wordCount, int charCount) {
    printf("\n===============================================\n");
    printf("              Grateful Text Statistics        \n");
    printf("===============================================\n");
    printf("Lines Counted:  %d\n", lineCount);
    printf("Words Counted:  %d\n", wordCount);
    printf("Characters Counted: %d\n", charCount);
    printf("Thank you for using this text statistics tool!\n");
    printf("===============================================\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    int lineCount, wordCount, charCount;

    countTextProperties(filename, &lineCount, &wordCount, &charCount);
    displayResults(lineCount, wordCount, charCount);

    return EXIT_SUCCESS;
}