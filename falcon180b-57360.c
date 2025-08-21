//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: future-proof
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 100

// Function to count the number of words in a string
int countWords(char *str) {
    int count = 0;
    char *word = strtok(str, " ");

    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }

    return count;
}

// Function to count the number of characters in a string
int countChars(char *str) {
    int count = 0;

    while (*str!= '\0') {
        count++;
        str++;
    }

    return count;
}

// Function to count the number of lines in a string
int countLines(char *str) {
    int count = 0;
    char *line = strtok(str, "\n");

    while (line!= NULL) {
        count++;
        line = strtok(NULL, "\n");
    }

    return count;
}

// Function to count the number of sentences in a string
int countSentences(char *str) {
    int count = 0;
    char *sentence = strtok(str, ".?!");

    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".?!");
    }

    return count;
}

// Function to print the word count statistics
void printStats(char *str) {
    int numWords = countWords(str);
    int numChars = countChars(str);
    int numLines = countLines(str);
    int numSentences = countSentences(str);

    printf("Number of words: %d\n", numWords);
    printf("Number of characters: %d\n", numChars);
    printf("Number of lines: %d\n", numLines);
    printf("Number of sentences: %d\n", numSentences);
}

int main() {
    char input[MAX_WORD_LENGTH];

    printf("Enter a string: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    printStats(input);

    return 0;
}