//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_BUFFER 1024

void countWordsInFile(FILE *file, int *wordCount, int *lineCount, int *charCount) {
    char buffer[MAX_BUFFER];
    int inWord = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        (*lineCount)++;
        (*charCount) += strlen(buffer);
        
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (isalpha(buffer[i]) || isdigit(buffer[i])) {
                if (!inWord) {
                    inWord = 1;
                    (*wordCount)++;
                }
            } else {
                inWord = 0; // Reached the end of a word
            }
        }
    }
}

void displayCounts(int wordCount, int lineCount, int charCount) {
    printf("Word Count: %d\n", wordCount);
    printf("Line Count: %d\n", lineCount);
    printf("Character Count: %d\n", charCount);
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    int wordCount = 0, lineCount = 0, charCount = 0;

    countWordsInFile(file, &wordCount, &lineCount, &charCount);
    fclose(file);

    displayCounts(wordCount, lineCount, charCount);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    processFile(argv[1]);
    return EXIT_SUCCESS;
}