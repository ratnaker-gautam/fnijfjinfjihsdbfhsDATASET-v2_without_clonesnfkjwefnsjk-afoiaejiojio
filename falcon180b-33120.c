//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 500
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int numSentences;

void addSentence(char* sentence) {
    if (numSentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(sentence);
    if (length < MIN_SENTENCE_LENGTH) {
        printf("Error: Sentence must be at least %d characters long.\n", MIN_SENTENCE_LENGTH);
        return;
    }

    strcpy(sentences[numSentences].text, sentence);
    sentences[numSentences].length = length;
    numSentences++;
}

void printSentences() {
    for (int i = 0; i < numSentences; i++) {
        printf("%s\n", sentences[i].text);
    }
}

void summarize() {
    int totalLength = 0;
    for (int i = 0; i < numSentences; i++) {
        totalLength += sentences[i].length;
    }

    int summaryLength = totalLength / numSentences;

    char summary[MAX_SENTENCE_LENGTH];
    summary[0] = '\0';

    for (int i = 0; i < numSentences; i++) {
        int sentenceLength = sentences[i].length;
        int wordsInSentence = 0;

        for (int j = 0; j < sentenceLength; j++) {
            if (isspace(sentences[i].text[j])) {
                wordsInSentence++;
            }
        }

        if (wordsInSentence > summaryLength) {
            strcat(summary, sentences[i].text);
            strcat(summary, " ");
        } else {
            strcat(summary, sentences[i].text);
            strcat(summary, " ");
            summaryLength -= wordsInSentence + 1;
        }
    }

    printf("Summary:\n%s\n", summary);
}

int main() {
    addSentence("The quick brown fox jumps over the lazy dog.");
    addSentence("The lazy dog sleeps all day.");
    addSentence("The quick brown fox is very active.");

    printSentences();

    summarize();

    return 0;
}