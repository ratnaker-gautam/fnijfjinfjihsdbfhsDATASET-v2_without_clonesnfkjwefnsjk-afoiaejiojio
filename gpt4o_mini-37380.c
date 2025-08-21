//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// A simple yet effective Word Count Tool
// Inspired by how words dance through the pages of a book.

void displayUsage() {
    printf("Word Count Tool\n");
    printf("Usage: ./wordcount <filename>\n");
    printf("Counts the number of words, lines, and characters in the specified file.\n");
}

int isSpace(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

void countWordsLinesChars(FILE *file, long *wordCount, long *lineCount, long *charCount) {
    char ch;
    int inWord = 0;

    *wordCount = 0;
    *lineCount = 0;
    *charCount = 0;

    while ((ch = fgetc(file)) != EOF) {
        (*charCount)++;
        
        if (ch == '\n') {
            (*lineCount)++;
        }

        if (isSpace(ch)) {
            if (inWord) {
                inWord = 0;
                (*wordCount)++;
            }
        } else {
            inWord = 1;
        }
    }
    
    // If the file ends while in a word, count it
    if (inWord) {
        (*wordCount)++;
    }
}

void printResults(const char *filename, long words, long lines, long chars) {
    printf("File: %s\n", filename);
    printf("Words: %ld\n", words);
    printf("Lines: %ld\n", lines);
    printf("Characters: %ld\n", chars);
}

int main(int argc, char *argv[]) {
    // A warm welcome to the user!
    printf("Welcome to the Word Count Tool!\n");

    if (argc != 2) {
        displayUsage();
        return 1;
    }

    const char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        perror("Error opening the file");
        return 1;
    }

    long totalWords, totalLines, totalChars;
    countWordsLinesChars(file, &totalWords, &totalLines, &totalChars);
    fclose(file);

    printResults(filename, totalWords, totalLines, totalChars);

    printf("Thank you for using the Word Count Tool! Happy counting!\n");
    return 0;
}