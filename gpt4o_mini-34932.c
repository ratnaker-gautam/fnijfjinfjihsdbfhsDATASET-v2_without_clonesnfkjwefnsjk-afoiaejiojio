//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h> // To use isspace function
#include <string.h>

#define MAX_LINE_LENGTH 1024

void displayBanner() {
    printf("******************************************\n");
    printf("*            C WORD COUNT TOOL          *\n");
    printf("*          By Your Creative Assistant    *\n");
    printf("******************************************\n");
}

void countElements(FILE *file, int *lines, int *words, int *chars) {
    char line[MAX_LINE_LENGTH];
    *lines = *words = *chars = 0;

    while (fgets(line, sizeof(line), file)) {
        (*lines)++; // Increment line count
        *chars += strlen(line); // Increment character count
        
        // Count words in the line
        char *ptr = line;
        int inWord = 0;

        while (*ptr) {
            if (isspace((unsigned char)*ptr)) {
                if (inWord) {
                    inWord = 0; // End of a word
                }
            } else {
                if (!inWord) {
                    inWord = 1; // Start of a word
                    (*words)++;
                }
            }
            ptr++;
        }
    }
}

void printResults(int lines, int words, int chars) {
    printf("\nResults:\n");
    printf("--------\n");
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", chars);
    printf("--------\n");
}

int main(int argc, char *argv[]) {
    // Check command line arguments
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    displayBanner();
    
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    int lines, words, chars;
    countElements(file, &lines, &words, &chars);
    fclose(file);

    printResults(lines, words, chars);

    return 0;
}