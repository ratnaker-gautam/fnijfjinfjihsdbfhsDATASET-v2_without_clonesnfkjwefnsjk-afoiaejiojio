//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the number of words in a string
int countWords(char *str) {
    int words = 0;
    int inWord = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t') {
            inWord = 0;
        } else if (!inWord) {
            inWord = 1;
            words++;
        }
    }

    return words;
}

// Function to count the number of characters in a string
int countChars(char *str) {
    int chars = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        chars++;
    }

    return chars;
}

// Function to count the number of lines in a string
int countLines(char *str) {
    int lines = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            lines++;
        }
    }

    return lines;
}

// Function to print the results of the word count
void printResults(int words, int chars, int lines) {
    printf("Words: %d\n", words);
    printf("Characters: %d\n", chars);
    printf("Lines: %d\n", lines);
}

// Main function
int main() {
    // Get the input string from the user
    char str[1000];
    printf("Enter a string: ");
    fgets(str, 1000, stdin);

    // Count the number of words, characters, and lines in the string
    int words = countWords(str);
    int chars = countChars(str);
    int lines = countLines(str);

    // Print the results of the word count
    printResults(words, chars, lines);

    return 0;
}