//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SUMMARIES 10
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SUMMARIES];
    int numSentences;
} Summary;

void initializeSummary(Summary* summary) {
    summary->numSentences = 0;
}

int addSentence(Summary* summary, char* text, int length) {
    if (summary->numSentences >= MAX_SUMMARIES) {
        return 0;
    }

    Sentence sentence;
    strncpy(sentence.text, text, MAX_SENTENCE_LENGTH);
    sentence.length = length;

    summary->sentences[summary->numSentences++] = sentence;

    return 1;
}

void printSummary(Summary* summary) {
    for (int i = 0; i < summary->numSentences; i++) {
        printf("%s\n", summary->sentences[i].text);
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char inputText[MAX_SENTENCE_LENGTH];
    int inputLength = 0;

    Summary summary;
    initializeSummary(&summary);

    while (fgets(inputText, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        inputLength = strlen(inputText);

        if (inputLength < MIN_SENTENCE_LENGTH) {
            continue;
        }

        char* sentenceStart = inputText;
        char* sentenceEnd = inputText + inputLength - 1;

        while (isspace(*sentenceEnd)) {
            sentenceEnd--;
        }

        addSentence(&summary, sentenceStart, sentenceEnd - sentenceStart + 1);
    }

    fclose(inputFile);

    printSummary(&summary);

    return 0;
}