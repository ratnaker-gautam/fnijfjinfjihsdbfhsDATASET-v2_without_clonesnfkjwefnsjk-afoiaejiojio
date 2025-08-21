//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100

// Function to count the number of words in a string
int countWords(char *str) {
    int count = 0;
    char *token = strtok(str, " \t\n\r\f\v.,?!;:");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, " \t\n\r\f\v.,?!;:");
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

// Function to count the number of sentences in a string
int countSentences(char *str) {
    int count = 0;
    char *token = strtok(str, ".?!");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, ".?!");
    }
    return count;
}

// Function to count the number of paragraphs in a string
int countParagraphs(char *str) {
    int count = 0;
    char *token = strtok(str, "\n\r");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, "\n\r");
    }
    return count;
}

// Function to print the word count statistics
void printStats(char *str, int words, int chars, int sentences, int paragraphs) {
    printf("Number of words: %d\n", words);
    printf("Number of characters: %d\n", chars);
    printf("Number of sentences: %d\n", sentences);
    printf("Number of paragraphs: %d\n", paragraphs);
}

int main() {
    char input[MAX_WORD_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_WORD_LENGTH, stdin);
    int words = countWords(input);
    int chars = countChars(input);
    int sentences = countSentences(input);
    int paragraphs = countParagraphs(input);
    printStats(input, words, chars, sentences, paragraphs);
    return 0;
}