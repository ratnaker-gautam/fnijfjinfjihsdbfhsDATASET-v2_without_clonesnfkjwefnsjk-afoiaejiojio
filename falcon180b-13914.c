//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

// Function to count words in a string
int countWords(char* str) {
    int count = 0;
    char* word = strtok(str, " \t\r\n\f\v");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " \t\r\n\f\v");
    }
    return count;
}

// Function to count characters in a string
int countChars(char* str) {
    int count = 0;
    while (*str!= '\0') {
        count++;
        str++;
    }
    return count;
}

// Function to count lines in a string
int countLines(char* str) {
    int count = 0;
    char* line = strtok(str, "\n");
    while (line!= NULL) {
        count++;
        line = strtok(NULL, "\n");
    }
    return count;
}

int main() {
    // Prompt user for input
    char input[10000];
    printf("Enter text: ");
    fgets(input, 10000, stdin);

    // Count words, characters, and lines
    int numWords = countWords(input);
    int numChars = countChars(input);
    int numLines = countLines(input);

    // Print results
    printf("Number of words: %d\n", numWords);
    printf("Number of characters: %d\n", numChars);
    printf("Number of lines: %d\n", numLines);

    return 0;
}