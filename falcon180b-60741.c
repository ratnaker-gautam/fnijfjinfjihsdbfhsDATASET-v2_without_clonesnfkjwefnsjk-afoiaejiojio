//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: genious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000

typedef struct {
    char* text;
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int numSentences;

void addSentence(char* sentence) {
    if (numSentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }
    sentences[numSentences].text = malloc(strlen(sentence) + 1);
    if (sentences[numSentences].text == NULL) {
        printf("Error: Memory allocation failed.\n");
        return;
    }
    strcpy(sentences[numSentences].text, sentence);
    sentences[numSentences].length = strlen(sentence);
    numSentences++;
}

void printSentences() {
    for (int i = 0; i < numSentences; i++) {
        printf("%s\n", sentences[i].text);
    }
}

void freeSentences() {
    for (int i = 0; i < numSentences; i++) {
        free(sentences[i].text);
    }
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    bool firstSentence = true;

    printf("Enter text to summarize:\n");
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        if (firstSentence) {
            firstSentence = false;
            continue;
        }
        addSentence(input);
    }

    int totalLength = 0;
    for (int i = 0; i < numSentences; i++) {
        totalLength += sentences[i].length;
    }

    int maxSummaryLength = (int) (totalLength * 0.1);
    if (maxSummaryLength < 1) {
        maxSummaryLength = 1;
    }

    char* summary = malloc(maxSummaryLength + 1);
    if (summary == NULL) {
        printf("Error: Memory allocation failed.\n");
        return 1;
    }

    int summaryLength = 0;
    for (int i = 0; i < numSentences; i++) {
        if (summaryLength >= maxSummaryLength) {
            break;
        }
        int j;
        for (j = 0; j < sentences[i].length; j++) {
            if (isspace(sentences[i].text[j])) {
                break;
            }
        }
        if (j > 0) {
            strncat(summary, sentences[i].text, j);
            summaryLength += j;
        }
    }

    printf("Summary:\n%s\n", summary);

    free(summary);
    freeSentences();

    return 0;
}