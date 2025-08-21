//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: creative
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

// Function to count the number of words in a sentence
int countWords(char sentence[]) {
    int count = 0;
    char *word = strtok(sentence, ",.?!;:");

    while (word!= NULL) {
        count++;
        word = strtok(NULL, ",.?!;:");
    }

    return count;
}

// Function to count the number of sentences in a paragraph
int countSentences(char paragraph[]) {
    int count = 0;
    char *sentence = strtok(paragraph, ".?!");

    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".?!");
    }

    return count;
}

// Function to count the number of paragraphs in a text
int countParagraphs(char text[]) {
    int count = 0;
    char *paragraph = strtok(text, "\n");

    while (paragraph!= NULL) {
        count++;
        paragraph = strtok(NULL, "\n");
    }

    return count;
}

// Function to count the number of words, sentences, and paragraphs in a text
void analyzeText(char text[]) {
    int numWords = countWords(text);
    int numSentences = countSentences(text);
    int numParagraphs = countParagraphs(text);

    printf("Number of words: %d\n", numWords);
    printf("Number of sentences: %d\n", numSentences);
    printf("Number of paragraphs: %d\n", numParagraphs);
}

int main() {
    char text[MAX_SENTENCE_LENGTH];

    printf("Enter a text to analyze: ");
    fgets(text, MAX_SENTENCE_LENGTH, stdin);

    analyzeText(text);

    return 0;
}