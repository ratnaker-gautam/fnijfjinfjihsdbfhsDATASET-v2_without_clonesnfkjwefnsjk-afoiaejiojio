//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

// Function to count the number of words in a string
int countWords(char* str) {
    int count = 0;
    char* word = strtok(str, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to count the number of characters in a string
int countChars(char* str) {
    int count = 0;
    while (*str!= '\0') {
        count++;
        str++;
    }
    return count;
}

// Function to count the number of lines in a string
int countLines(char* str) {
    int count = 0;
    char* line = strtok(str, "\n");
    while (line!= NULL) {
        count++;
        line = strtok(NULL, "\n");
    }
    return count;
}

// Function to print the word count, character count, and line count
void printCounts(char* str, int wordCount, int charCount, int lineCount) {
    printf("Word count: %d\n", wordCount);
    printf("Character count: %d\n", charCount);
    printf("Line count: %d\n", lineCount);
}

int main() {
    char input[MAX_LINE_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LINE_LENGTH, stdin);

    // Remove any trailing newline character
    input[strcspn(input, "\n")] = '\0';

    // Count the number of words, characters, and lines
    int wordCount = countWords(input);
    int charCount = countChars(input);
    int lineCount = countLines(input);

    // Print the counts
    printCounts(input, wordCount, charCount, lineCount);

    return 0;
}