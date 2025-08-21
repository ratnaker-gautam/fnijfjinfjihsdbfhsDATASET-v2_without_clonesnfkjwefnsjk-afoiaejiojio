//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to count words in a string
int countWords(char *str) {
    int count = 0;
    char *token;

    token = strtok(str, " ");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, " ");
    }

    return count;
}

// Function to count lines in a file
int countLines(FILE *file) {
    int count = 0;
    char ch;

    rewind(file);
    while ((ch = fgetc(file))!= EOF) {
        if (ch == '\n') {
            count++;
        }
    }

    return count;
}

// Function to count characters in a file
int countChars(FILE *file) {
    int count = 0;
    char ch;

    rewind(file);
    while ((ch = fgetc(file))!= EOF) {
        count++;
    }

    return count;
}

// Function to print statistics of a file
void printStats(char *filename, int lines, int words, int chars) {
    printf("File: %s\n", filename);
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", chars);
}

int main(int argc, char *argv[]) {
    FILE *file;
    int lines, words, chars;

    // Check if the file exists
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: File not found.\n");
        return 1;
    }

    // Count lines, words, and characters
    lines = countLines(file);
    words = countWords(NULL);
    chars = countChars(file);

    // Print statistics
    printStats(argv[1], lines, words, chars);

    fclose(file);
    return 0;
}