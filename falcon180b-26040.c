//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCES 1000
#define MAX_WORDS 5000

// Function to count words in a sentence
int countWords(char sentence[]) {
    int count = 0;
    char *token;

    // Tokenize the sentence
    token = strtok(sentence, ",.?!;:");

    while (token!= NULL) {
        count++;
        token = strtok(NULL, ",.?!;:");
    }

    return count;
}

// Function to count sentences in the text
int countSentences(char text[]) {
    int count = 0;
    char *sentence;

    // Tokenize the text into sentences
    sentence = strtok(text, ".?!");

    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".?!");
    }

    return count;
}

// Function to count words in the text
int countWordsInText(char text[]) {
    int count = 0;
    char *sentence;
    char *token;

    // Tokenize the text into sentences
    sentence = strtok(text, ".?!");

    while (sentence!= NULL) {
        // Tokenize the sentence into words
        token = strtok(sentence, ",.?!;:");

        while (token!= NULL) {
            count++;
            token = strtok(NULL, ",.?!;:");
        }

        sentence = strtok(NULL, ".?!");
    }

    return count;
}

int main() {
    char text[MAX_SENTENCES][MAX_WORD_LENGTH];
    int numSentences = 0;
    int totalWords = 0;

    printf("Enter the text to analyze: ");
    fgets(text[numSentences], MAX_WORD_LENGTH, stdin);

    // Loop until the user enters an empty line
    while (fgets(text[numSentences], MAX_WORD_LENGTH, stdin)!= NULL) {
        numSentences++;
    }

    // Analyze the text
    for (int i = 0; i < numSentences; i++) {
        totalWords += countWords(text[i]);
    }

    printf("Total words: %d\n", totalWords);

    return 0;
}