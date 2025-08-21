//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 128

void countWordsAndLines(const char *filename, int *lineCount, int *wordCount) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    *lineCount = 0;
    *wordCount = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        (*lineCount)++;
 
        char *token = strtok(line, " \n\r\t");
        while (token != NULL) {
            (*wordCount)++;
            token = strtok(NULL, " \n\r\t");
        }
    }

    fclose(file);
}

void printFileWithLineNumbers(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int lineNum = 1;

    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%d: %s", lineNum++, line);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    int lineCount = 0;
    int wordCount = 0;

    countWordsAndLines(filename, &lineCount, &wordCount);
    
    printf("File: %s\n", filename);
    printf("Lines: %d\n", lineCount);
    printf("Words: %d\n\n", wordCount);
    
    printf("Contents of the file with line numbers:\n");
    printFileWithLineNumbers(filename);

    return EXIT_SUCCESS;
}