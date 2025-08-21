//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_WORD_LENGTH 3

// Function declarations
int countWords(char* sentence);
int countSentences(char* text);
void tokenize(char* text, char** sentences);
void printSummary(char** sentences, int numSentences);

int main() {
    char text[MAX_SENTENCE_LENGTH];
    char* sentences[MAX_SENTENCES];
    int numSentences;

    // Get input text from user
    printf("Enter the text to summarize: ");
    fgets(text, MAX_SENTENCE_LENGTH, stdin);

    // Count number of sentences in the text
    numSentences = countSentences(text);

    // Tokenize the text into sentences
    tokenize(text, sentences);

    // Print the summary
    printSummary(sentences, numSentences);

    return 0;
}

int countWords(char* sentence) {
    int count = 0;
    char* word = strtok(sentence, " ");

    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }

    return count;
}

int countSentences(char* text) {
    int count = 0;
    char* sentence = strtok(text, ".");

    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".");
    }

    return count;
}

void tokenize(char* text, char** sentences) {
    char* sentence = strtok(text, ".");
    int sentenceIndex = 0;

    while (sentence!= NULL) {
        sentences[sentenceIndex] = sentence;
        sentenceIndex++;
        sentence = strtok(NULL, ".");
    }
}

void printSummary(char** sentences, int numSentences) {
    int i;
    int maxWords = 0;
    int maxWordCount = 0;

    for (i = 0; i < numSentences; i++) {
        int wordCount = countWords(sentences[i]);

        if (wordCount > maxWordCount && wordCount >= MIN_WORD_LENGTH) {
            maxWordCount = wordCount;
            maxWords = i;
        }
    }

    printf("Summary:\n");
    printf("==========\n");
    printf("Number of sentences: %d\n", numSentences);
    printf("Longest sentence (%d words):\n%s\n", maxWordCount, sentences[maxWords]);
}