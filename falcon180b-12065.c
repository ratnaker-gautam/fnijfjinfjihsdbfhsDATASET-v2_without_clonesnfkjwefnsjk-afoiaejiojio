//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_SIZE 100 // Maximum size of a word
#define MAX_LINE_SIZE 1000 // Maximum size of a line

// Function to count the number of words in a line
int countWords(char* line) {
    int count = 0;
    char* word = strtok(line, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to print the word count for each line
void printWordCount(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    char line[MAX_LINE_SIZE];
    int lineCount = 0;
    int wordCount = 0;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        lineCount++;
        wordCount += countWords(line);
    }

    printf("Total number of lines: %d\n", lineCount);
    printf("Total number of words: %d\n", wordCount);

    fclose(file);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    char* filename = argv[1];
    printWordCount(filename);

    return 0;
}