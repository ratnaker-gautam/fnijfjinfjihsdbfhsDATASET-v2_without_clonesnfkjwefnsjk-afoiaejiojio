//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Function to count the number of words in a sentence
int countWords(char* sentence) {
    int count = 0;
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to count the number of characters in a sentence
int countCharacters(char* sentence) {
    int count = 0;
    for (int i = 0; i < strlen(sentence); i++) {
        if (isalpha(sentence[i])) {
            count++;
        }
    }
    return count;
}

// Function to count the number of sentences in a paragraph
int countSentences(char* paragraph) {
    int count = 0;
    char* sentence = strtok(paragraph, ".");
    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".");
    }
    return count;
}

// Function to print the word count, character count, and sentence count for a given text
void printCounts(char* text) {
    int wordCount = countWords(text);
    int charCount = countCharacters(text);
    int sentenceCount = countSentences(text);

    printf("Word count: %d\n", wordCount);
    printf("Character count: %d\n", charCount);
    printf("Sentence count: %d\n", sentenceCount);
}

int main() {
    char text[1000];
    printf("Enter some text: ");
    fgets(text, sizeof(text), stdin);
    printCounts(text);
    return 0;
}