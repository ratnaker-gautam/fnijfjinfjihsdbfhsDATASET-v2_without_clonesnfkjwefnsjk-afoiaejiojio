//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

// Function to count words in a string
int countWords(char *string) {
    int count = 0;
    char *word = strtok(string, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to count characters in a string
int countCharacters(char *string) {
    int count = 0;
    for (int i = 0; string[i]!= '\0'; i++) {
        if (isalpha(string[i])) {
            count++;
        }
    }
    return count;
}

// Function to count sentences in a string
int countSentences(char *string) {
    int count = 0;
    char *sentence = strtok(string, ".");
    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".");
    }
    return count;
}

// Function to count paragraphs in a string
int countParagraphs(char *string) {
    int count = 0;
    char *paragraph = strtok(string, "\n");
    while (paragraph!= NULL) {
        count++;
        paragraph = strtok(NULL, "\n");
    }
    return count;
}

// Function to print word count, character count, sentence count, and paragraph count
void printCounts(char *string) {
    int wordCount = countWords(string);
    int charCount = countCharacters(string);
    int sentenceCount = countSentences(string);
    int paragraphCount = countParagraphs(string);

    printf("Word count: %d\n", wordCount);
    printf("Character count: %d\n", charCount);
    printf("Sentence count: %d\n", sentenceCount);
    printf("Paragraph count: %d\n", paragraphCount);
}

int main() {
    char string[200];
    printf("Enter a string: ");
    fgets(string, 200, stdin);
    printCounts(string);
    return 0;
}