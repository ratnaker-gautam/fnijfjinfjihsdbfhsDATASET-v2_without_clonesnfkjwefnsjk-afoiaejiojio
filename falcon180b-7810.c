//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 500
#define MAX_SENTENCE_COUNT 1000

typedef struct {
    int length;
    char *text;
} Sentence;

Sentence sentences[MAX_SENTENCE_COUNT];
int sentenceCount = 0;

void addSentence(char *text) {
    if (sentenceCount >= MAX_SENTENCE_COUNT) {
        printf("Error: Too many sentences.\n");
        exit(1);
    }

    int length = strlen(text);
    if (length > MAX_SENTENCE_LENGTH) {
        printf("Warning: Sentence truncated.\n");
        length = MAX_SENTENCE_LENGTH;
    }

    sentences[sentenceCount].length = length;
    sentences[sentenceCount].text = malloc(length + 1);
    strncpy(sentences[sentenceCount].text, text, length);
    sentences[sentenceCount].text[length] = '\0';

    sentenceCount++;
}

void summarize() {
    if (sentenceCount == 0) {
        printf("No sentences to summarize.\n");
        return;
    }

    int totalLength = 0;
    for (int i = 0; i < sentenceCount; i++) {
        totalLength += sentences[i].length;
    }

    int summaryLength = totalLength / 5;
    if (summaryLength == 0) {
        summaryLength = 1;
    }

    char *summary = malloc(summaryLength + 1);
    summary[0] = '\0';

    int currentLength = 0;
    for (int i = 0; i < sentenceCount; i++) {
        int sentenceLength = sentences[i].length;
        if (currentLength + sentenceLength > summaryLength) {
            break;
        }

        strncat(summary, sentences[i].text, sentenceLength);
        currentLength += sentenceLength;
    }

    printf("Summary:\n%s\n", summary);
}

int main() {
    addSentence("The quick brown fox jumps over the lazy dog.");
    addSentence("The lazy dog sleeps all day.");
    addSentence("The quick brown fox is very active.");

    summarize();

    return 0;
}