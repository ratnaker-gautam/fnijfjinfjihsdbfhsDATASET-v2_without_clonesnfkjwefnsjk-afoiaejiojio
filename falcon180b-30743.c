//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define SUMMARY_LENGTH_RATIO 0.1

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int numSentences;
} Text;

void addSentence(Text* text, const char* sentence) {
    if (text->numSentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence too long.\n");
        return;
    }

    strcpy(text->sentences[text->numSentences].text, sentence);
    text->sentences[text->numSentences].length = length;
    text->numSentences++;
}

void printSentences(const Text* text) {
    for (int i = 0; i < text->numSentences; i++) {
        printf("%s\n", text->sentences[i].text);
    }
}

void summarize(const Text* text, char* summary, int maxSummaryLength) {
    int totalLength = 0;
    for (int i = 0; i < text->numSentences; i++) {
        totalLength += text->sentences[i].length;
    }

    int summaryLength = (int) (totalLength * SUMMARY_LENGTH_RATIO);
    if (summaryLength > maxSummaryLength) {
        summaryLength = maxSummaryLength;
    }

    int currentSummaryLength = 0;
    int numSummarySentences = 0;

    for (int i = 0; i < text->numSentences; i++) {
        if (currentSummaryLength >= summaryLength) {
            break;
        }

        int sentenceLength = text->sentences[i].length;
        if (currentSummaryLength + sentenceLength > summaryLength) {
            sentenceLength = summaryLength - currentSummaryLength;
        }

        strncat(summary, text->sentences[i].text, sentenceLength);
        currentSummaryLength += sentenceLength;
        numSummarySentences++;
    }

    summary[summaryLength] = '\0';
    printf("Summary:\n%s\n", summary);
}

int main() {
    Text text;
    text.numSentences = 0;

    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)) {
        addSentence(&text, input);
    }

    char summary[MAX_SENTENCE_LENGTH];
    summarize(&text, summary, MAX_SENTENCE_LENGTH);

    return 0;
}