//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000 // maximum length of a sentence
#define MAX_SENTENCES 1000 // maximum number of sentences to summarize
#define SUMMARY_LENGTH 200 // maximum length of summary

typedef struct {
    char *text;
    int length;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int numSentences;

void addSentence(char *text) {
    if (numSentences >= MAX_SENTENCES) {
        printf("Error: Too many sentences.\n");
        exit(1);
    }
    sentences[numSentences].text = strdup(text);
    sentences[numSentences].length = strlen(text);
    numSentences++;
}

void summarize() {
    if (numSentences == 0) {
        printf("No sentences to summarize.\n");
        exit(1);
    }
    int totalLength = 0;
    for (int i = 0; i < numSentences; i++) {
        totalLength += sentences[i].length;
    }
    int summaryLength = (SUMMARY_LENGTH * numSentences) / totalLength;
    char *summary = malloc(SUMMARY_LENGTH + 1);
    summary[0] = '\0';
    int currentLength = 0;
    for (int i = 0; i < numSentences; i++) {
        int sentenceLength = (sentences[i].length * summaryLength) / totalLength;
        strncat(summary, sentences[i].text, sentenceLength);
        currentLength += sentenceLength;
        if (currentLength >= SUMMARY_LENGTH) {
            break;
        }
    }
    printf("Summary:\n%s\n", summary);
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0'; // remove newline character
        if (strlen(input) > 0) {
            addSentence(input);
        }
    }
    summarize();
    return 0;
}