//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

// Function to remove leading/trailing spaces from a string
void removeSpaces(char* str) {
    int i, j;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (isspace(str[i]) || isspace(str[j])) {
            memmove(&str[i], &str[i+1], j - i);
            str[j] = '\0';
        }
    }
}

// Function to count words in a string
int countWords(char* str) {
    int count = 0;
    char* word = strtok(str, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to count characters in a string
int countCharacters(char* str) {
    int count = 0;
    while (*str!= '\0') {
        count++;
        str++;
    }
    return count;
}

// Function to count sentences in a string
int countSentences(char* str) {
    int count = 0;
    char* sentence = strtok(str, ".?!");
    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".?!");
    }
    return count;
}

int main() {
    char input[MAX_WORD_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Remove leading/trailing spaces
    removeSpaces(input);

    // Count words, characters and sentences
    int wordCount = countWords(input);
    int charCount = countCharacters(input);
    int sentenceCount = countSentences(input);

    // Print results
    printf("Word count: %d\n", wordCount);
    printf("Character count: %d\n", charCount);
    printf("Sentence count: %d\n", sentenceCount);

    return 0;
}