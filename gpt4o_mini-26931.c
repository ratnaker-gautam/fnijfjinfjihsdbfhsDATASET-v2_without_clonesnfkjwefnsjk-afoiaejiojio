//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void displayUsage(const char *programName) {
    printf("Usage: %s <filename>\n", programName);
    printf("Counts words, lines, and characters in the specified file.\n");
}

void countFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }
    
    int c;
    int inWord = 0;
    int wordCount = 0;
    int lineCount = 0;
    int charCount = 0;

    while ((c = fgetc(file)) != EOF) {
        charCount++;
        if (c == '\n') {
            lineCount++;
        }
        if (isspace(c)) {
            inWord = 0; // We're outside a word
        } else {
            if (inWord == 0) {
                wordCount++;
                inWord = 1; // We're inside a word
            }
        }
    }

    // If the file ends without a newline, count the last line
    if (charCount > 0 && c == EOF) {
        lineCount++;
    }

    fclose(file);

    printf("Reading file: %s\n", filename);
    printf("Total Characters: %d\n", charCount);
    printf("Total Words: %d\n", wordCount);
    printf("Total Lines: %d\n", lineCount);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        displayUsage(argv[0]);
        return 1;
    }
    
    countFile(argv[1]);
    
    return 0;
}