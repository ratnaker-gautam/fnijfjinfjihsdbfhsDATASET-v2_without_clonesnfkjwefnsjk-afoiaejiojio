//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100

// Function Prototypes
void countWordsInLine(char *line, int *totalWords, int *totalChars);
void processFile(const char *fileName, int *totalWords, int *totalChars);
void trimNewline(char *line);

int main(int argc, char *argv[]) {
    // Ensure there is a file name argument passed
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_name>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *fileName = argv[1];
    int totalWords = 0;
    int totalChars = 0;
    
    processFile(fileName, &totalWords, &totalChars);
    
    printf("Total words: %d\n", totalWords);
    printf("Total characters: %d\n", totalChars);
    
    return EXIT_SUCCESS;
}

// Process the file to count words and characters
void processFile(const char *fileName, int *totalWords, int *totalChars) {
    FILE *file = fopen(fileName, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        trimNewline(line);
        countWordsInLine(line, totalWords, totalChars);
    }

    fclose(file);
}

// Trim the newline character from the end of a line
void trimNewline(char *line) {
    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
        line[len - 1] = '\0';
    }
}

// Count words and characters in a single line
void countWordsInLine(char *line, int *totalWords, int *totalChars) {
    char *token = strtok(line, " ");
    while (token != NULL) {
        // Count characters only if the word is valid
        if (isalnum(token[0])) {
            (*totalWords)++;
            *totalChars += strlen(token);
        }
        token = strtok(NULL, " ");
    }
    // Count characters for the newline
    *totalChars += strlen(line) + 1; // Include the newline character
}