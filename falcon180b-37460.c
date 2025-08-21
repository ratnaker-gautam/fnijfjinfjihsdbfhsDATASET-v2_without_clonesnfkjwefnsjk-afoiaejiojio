//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

// Function to count the number of words in a sentence
int countWords(char* sentence) {
    int count = 0;
    char* word = strtok(sentence, ",.?!;:");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, ",.?!;:");
    }
    return count;
}

// Function to count the number of sentences in a paragraph
int countSentences(char* paragraph) {
    int count = 0;
    char* sentence = strtok(paragraph, ".?!");
    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".?!");
    }
    return count;
}

// Function to count the number of paragraphs in a text
int countParagraphs(char* text) {
    int count = 0;
    char* paragraph = strtok(text, "\n");
    while (paragraph!= NULL) {
        count++;
        paragraph = strtok(NULL, "\n");
    }
    return count;
}

// Function to print the word count statistics
void printStats(int wordCount, int sentenceCount, int paragraphCount) {
    printf("Total words: %d\n", wordCount);
    printf("Total sentences: %d\n", sentenceCount);
    printf("Total paragraphs: %d\n", paragraphCount);
}

// Main function to read the input text and call the counting functions
int main() {
    char text[MAX_SENTENCE_LENGTH];
    printf("Enter the text: ");
    fgets(text, MAX_SENTENCE_LENGTH, stdin);
    int wordCount = countWords(text);
    int sentenceCount = countSentences(text);
    int paragraphCount = countParagraphs(text);
    printStats(wordCount, sentenceCount, paragraphCount);
    return 0;
}