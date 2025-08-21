//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_SUMMARY_LENGTH 1000
#define MAX_LINE_LENGTH 256

void readText(const char* filename, char* text) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }
    fread(text, sizeof(char), MAX_TEXT_LENGTH, file);
    fclose(file);
}

int countSentences(const char* text) {
    int count = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == '.' || text[i] == '!' || text[i] == '?') {
            count++;
        }
    }
    return count;
}

void extractSentences(const char* text, char sentences[][MAX_LINE_LENGTH], int* sentenceCount) {
    char* token;
    char* textCopy = strdup(text);
    token = strtok(textCopy, ".!?");
    
    while(token != NULL && *sentenceCount < MAX_SUMMARY_LENGTH) {
        strcpy(sentences[*sentenceCount], token);
        (*sentenceCount)++;
        token = strtok(NULL, ".!?");
    }
    free(textCopy);
}

void calculateScores(char sentences[][MAX_LINE_LENGTH], int sentenceCount, const char* keywords[], int keywordCount, int* scores) {
    for (int i = 0; i < sentenceCount; i++) {
        scores[i] = 0;
        for (int j = 0; j < keywordCount; j++) {
            if (strstr(sentences[i], keywords[j]) != NULL) {
                scores[i]++;
            }
        }
    }
}

void summarizeText(char sentences[][MAX_LINE_LENGTH], int sentenceCount, int* scores, int summarySize, char* summary) {
    for (int i = 0; i < summarySize; i++) {
        int maxScoreIndex = -1;
        for (int j = 0; j < sentenceCount; j++) {
            if (scores[j] >= 0 && (maxScoreIndex == -1 || scores[j] > scores[maxScoreIndex])) {
                maxScoreIndex = j;
            }
        }
        if (maxScoreIndex != -1) {
            strcat(summary, sentences[maxScoreIndex]);
            strcat(summary, ". ");
            scores[maxScoreIndex] = -1; // Mark as used
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char text[MAX_TEXT_LENGTH] = {0};
    readText(argv[1], text);

    char sentences[MAX_SUMMARY_LENGTH][MAX_LINE_LENGTH];
    int sentenceCount = 0;
    extractSentences(text, sentences, &sentenceCount);

    const char* keywords[] = {"important", "key", "highlight"}; // Add more keywords as needed
    int keywordCount = sizeof(keywords) / sizeof(keywords[0]);
    int scores[MAX_SUMMARY_LENGTH] = {0};

    calculateScores(sentences, sentenceCount, keywords, keywordCount, scores);

    char summary[MAX_SUMMARY_LENGTH] = {0};
    summarizeText(sentences, sentenceCount, scores, 5, summary); // Summarize to 5 sentences

    printf("Summary:\n%s\n", summary);

    return EXIT_SUCCESS;
}