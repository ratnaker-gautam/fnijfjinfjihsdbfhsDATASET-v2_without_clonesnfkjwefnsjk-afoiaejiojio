//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void countWordsAndLines(const char *filename, int *wordCount, int *lineCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    *wordCount = 0;
    *lineCount = 0;

    while (fgets(line, sizeof(line), file)) {
        (*lineCount)++;
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            (*wordCount)++;
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
}

int isValidFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        fclose(file);
        return 1; // File exists
    }
    return 0; // File does not exist
}

void printHelp() {
    printf("Usage: wordcount <filename>\n");
    printf("Counts the number of words and lines in the specified file.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printHelp();
        return EXIT_FAILURE;
    }

    char *filename = argv[1];
    
    if (!isValidFile(filename)) {
        printf("Error: %s does not exist.\n", filename);
        return EXIT_FAILURE;
    }

    int wordCount = 0;
    int lineCount = 0;
    
    countWordsAndLines(filename, &wordCount, &lineCount);

    printf("File: %s\n", filename);
    printf("Lines: %d\n", lineCount);
    printf("Words: %d\n", wordCount);

    return EXIT_SUCCESS;
}