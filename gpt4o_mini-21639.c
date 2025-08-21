//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

// Function prototypes
void processText(FILE *file);
void countWords(char *line, int *wordCount);
void toUpperCase(char *str);
void printStatistics(int totalLines, int totalWords);

// Main function
int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    processText(file);
    fclose(file);
    return EXIT_SUCCESS;
}

// Function to process the text from the file
void processText(FILE *file) {
    char line[MAX_LINE_LENGTH];
    int totalLines = 0;
    int totalWords = 0;

    printf("Processing text...\n");

    while (fgets(line, sizeof(line), file)) {
        totalLines++;
        int wordCount = 0;
        countWords(line, &wordCount);
        totalWords += wordCount;
        toUpperCase(line); // Convert the line to uppercase
        printf("%s", line); // Print the processed line
    }

    printStatistics(totalLines, totalWords);
}

// Function to count words in a line
void countWords(char *line, int *wordCount) {
    char *token = strtok(line, " \n\r\t");
    while (token != NULL) {
        (*wordCount)++;
        token = strtok(NULL, " \n\r\t");
    }
}

// Function to convert a string to uppercase
void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to print the statistics of the processed text
void printStatistics(int totalLines, int totalWords) {
    printf("\nTotal Lines: %d\n", totalLines);
    printf("Total Words: %d\n", totalWords);
}