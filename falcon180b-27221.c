//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCES 1000

// Function to count words in a sentence
int countWords(char *sentence) {
    int count = 0;
    char *word = strtok(sentence, ",.?!;:");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, ",.?!;:");
    }
    return count;
}

// Function to count sentences in a paragraph
int countSentences(char *paragraph) {
    int count = 0;
    char *sentence = strtok(paragraph, ".?!;:");
    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".?!;:");
    }
    return count;
}

// Function to count paragraphs in a text
int countParagraphs(char *text) {
    int count = 0;
    char *paragraph = strtok(text, "\n");
    while (paragraph!= NULL) {
        count++;
        paragraph = strtok(NULL, "\n");
    }
    return count;
}

// Function to display word count
void displayWordCount(int wordCount) {
    printf("Total words: %d\n", wordCount);
}

// Function to display sentence count
void displaySentenceCount(int sentenceCount) {
    printf("Total sentences: %d\n", sentenceCount);
}

// Function to display paragraph count
void displayParagraphCount(int paragraphCount) {
    printf("Total paragraphs: %d\n", paragraphCount);
}

// Main function
int main() {
    char text[10000];
    printf("Enter the text:\n");
    fgets(text, sizeof(text), stdin);
    int wordCount = 0;
    int sentenceCount = 0;
    int paragraphCount = 0;
    char *token = strtok(text, "\n");
    while (token!= NULL) {
        if (strlen(token) > MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            exit(1);
        }
        wordCount += countWords(token);
        sentenceCount += countSentences(token);
        paragraphCount++;
        token = strtok(NULL, "\n");
    }
    displayWordCount(wordCount);
    displaySentenceCount(sentenceCount);
    displayParagraphCount(paragraphCount);
    return 0;
}