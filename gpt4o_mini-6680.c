//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILENAME_LENGTH 256
#define MAX_BUFFER_SIZE 1024

void countWordsInFile(const char *filename);
void printUsage(const char *programName);
int isDelimiter(char ch);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; ++i) {
        countWordsInFile(argv[i]);
    }

    return 0;
}

void countWordsInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char buffer[MAX_BUFFER_SIZE];
    int wordCount = 0;
    int inWord = 0;

    while (fgets(buffer, MAX_BUFFER_SIZE, file) != NULL) {
        for (int j = 0; j < strlen(buffer); ++j) {
            if (isDelimiter(buffer[j])) {
                if (inWord) {
                    wordCount++;
                    inWord = 0;
                }
            } else {
                inWord = 1;
            }
        }
        // If the line ends with a word, count it
        if (inWord) {
            wordCount++;
            inWord = 0;
        }
    }

    fclose(file);
    printf("File: %s, Word Count: %d\n", filename, wordCount);
}

void printUsage(const char *programName) {
    printf("Usage: %s <filename1> <filename2> ... <filenameN>\n", programName);
    printf("Counts the number of words in each specified file.\n");
}

int isDelimiter(char ch) {
    return isspace(ch) || ch == ',' || ch == '.' || ch == ';' || ch == '!' || ch == '?' || ch == '"' || ch == '\'' || ch == '(' || ch == ')' || ch == '{' || ch == '}' || ch == '[' || ch == ']';
}