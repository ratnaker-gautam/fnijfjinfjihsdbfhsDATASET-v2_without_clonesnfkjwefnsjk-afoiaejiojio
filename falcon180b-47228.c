//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100
#define MAX_SENTENCE_SIZE 1000

// Function to count words in a sentence
int countWords(char sentence[]) {
    int count = 0;
    char *token;
    token = strtok(sentence, " ");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to count sentences in a paragraph
int countSentences(char paragraph[]) {
    int count = 0;
    char *sentence;
    sentence = strtok(paragraph, ".");
    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".");
    }
    return count;
}

// Function to count paragraphs in a text
int countParagraphs(char text[]) {
    int count = 0;
    char *paragraph;
    paragraph = strtok(text, "\n");
    while (paragraph!= NULL) {
        count++;
        paragraph = strtok(NULL, "\n");
    }
    return count;
}

int main() {
    char text[MAX_SENTENCE_SIZE];
    printf("Enter a text: ");
    fgets(text, MAX_SENTENCE_SIZE, stdin);

    int numWords = countWords(text);
    int numSentences = countSentences(text);
    int numParagraphs = countParagraphs(text);

    printf("Number of words: %d\n", numWords);
    printf("Number of sentences: %d\n", numSentences);
    printf("Number of paragraphs: %d\n", numParagraphs);

    return 0;
}