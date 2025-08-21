//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SENTENCES 50
#define MAX_WORDS_PER_SENTENCE 100
#define MAX_WORD_LENGTH 50

char *sentences[MAX_SENTENCES];
int sentenceCount = 0;

void initializeSentences() {
    for (int i = 0; i < MAX_SENTENCES; i++) {
        sentences[i] = (char *)malloc(MAX_TEXT_LENGTH * sizeof(char));
    }
}

void cleanupSentences() {
    for (int i = 0; i < MAX_SENTENCES; i++) {
        free(sentences[i]);
    }
}

void splitIntoSentences(const char *text) {
    const char *delimiter = ".!?";
    char *textCopy = strdup(text);
    char *token = strtok(textCopy, delimiter);

    while (token != NULL && sentenceCount < MAX_SENTENCES) {
        sentences[sentenceCount++] = strdup(token);
        token = strtok(NULL, delimiter);
    }
    free(textCopy);
}

int countWords(const char *sentence) {
    int count = 0;
    char *token = strtok(strdup(sentence), " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

void summarizeText() {
    int totalWords = 0;
    int sentenceLength[MAX_SENTENCES] = {0};
    char *summary = (char *)malloc(MAX_TEXT_LENGTH * sizeof(char));
    summary[0] = '\0';

    for (int i = 0; i < sentenceCount; i++) {
        sentenceLength[i] = countWords(sentences[i]);
        totalWords += sentenceLength[i];
    }

    double avgWords = (double)totalWords / sentenceCount;

    for (int i = 0; i < sentenceCount; i++) {
        if (sentenceLength[i] > avgWords) {
            strcat(summary, sentences[i]);
            strcat(summary, ". ");
        }
    }

    printf("Summary:\n%s\n", summary);
    free(summary);
}

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Enter text to summarize (end with 'END'):\n");
    while (1) {
        fgets(text, MAX_TEXT_LENGTH, stdin);
        if (strncmp(text, "END", 3) == 0) {
            break;
        }
    }

    initializeSentences();
    splitIntoSentences(text);
    summarizeText();
    cleanupSentences();

    return 0;
}