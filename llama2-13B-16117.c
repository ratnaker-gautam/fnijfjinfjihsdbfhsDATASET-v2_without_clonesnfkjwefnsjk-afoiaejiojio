//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 20
#define MAX_LINE_LENGTH 100

// Function to count the number of words in a given string
int countWords(char *str) {
    int wordCount = 0;
    char *token;

    // Tokenize the string into individual words
    while ((token = strtok(str, " ")) != NULL) {
        // Check if the token is a word
        if (strlen(token) > 0 && token[0] != '\0') {
            wordCount++;
        }
    }

    return wordCount;
}

// Function to count the number of lines in a given string
int countLines(char *str) {
    int lineCount = 0;
    char *token;

    // Tokenize the string into individual lines
    while ((token = strtok(str, "\n")) != NULL) {
        // Check if the token is a line
        if (strlen(token) > 0 && token[0] != '\0') {
            lineCount++;
        }
    }

    return lineCount;
}

int main() {
    char input[MAX_LINE_LENGTH];
    char *wordList[MAX_WORD_LENGTH];
    int wordCount = 0;
    int lineCount = 0;

    // Get the input from the user
    printf("Enter a string: ");
    fgets(input, MAX_LINE_LENGTH, stdin);

    // Tokenize the input into individual words
    wordList[0] = strtok(input, " ");
    wordCount = countWords(wordList[0]);

    // Tokenize the input into individual lines
    char *token = strtok(wordList[0], "\n");
    while (token != NULL) {
        lineCount++;
        token = strtok(NULL, "\n");
    }

    // Print the results
    printf("Word count: %d\n", wordCount);
    printf("Line count: %d\n", lineCount);

    return 0;
}