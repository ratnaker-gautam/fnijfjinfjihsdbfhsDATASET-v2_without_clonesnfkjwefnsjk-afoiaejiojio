//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the number of words in a string
int wordCount(char *str) {
    int count = 0;
    int i = 0;
    int inWord = 0;

    while (str[i] != '\0') {
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t') {
            inWord = 0;
        } else if (!inWord) {
            inWord = 1;
            count++;
        }
        i++;
    }

    return count;
}

// Function to count the number of characters in a string
int charCount(char *str) {
    int count = 0;
    int i = 0;

    while (str[i] != '\0') {
        count++;
        i++;
    }

    return count;
}

// Function to count the number of lines in a string
int lineCount(char *str) {
    int count = 0;
    int i = 0;

    while (str[i] != '\0') {
        if (str[i] == '\n') {
            count++;
        }
        i++;
    }

    return count;
}

// Function to print the histogram of a string
void printHistogram(char *str) {
    int i = 0;
    int j = 0;
    int count = 0;

    while (str[i] != '\0') {
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t') {
            printf("%c: %d\n", str[i], count);
            count = 0;
        } else {
            count++;
        }
        i++;
    }

    printf("%c: %d\n", str[i], count);
}

// Function to test the text processing functions
int main() {
    char str[] = "This is a test string.\nThis is another line.\nThis is the last line.";

    printf("Word count: %d\n", wordCount(str));
    printf("Character count: %d\n", charCount(str));
    printf("Line count: %d\n", lineCount(str));
    printHistogram(str);

    return 0;
}