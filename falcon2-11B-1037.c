//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SUMMARY_LENGTH 200

typedef struct {
    char* text;
    char* summary;
} Summary;

Summary* generateSummary(char* input) {
    Summary* summary = (Summary*)malloc(sizeof(Summary));
    if (summary == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }

    summary->text = strdup(input);
    if (summary->text == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free(summary);
        return NULL;
    }

    char* sentence = strtok(summary->text, " \t\n\r");
    int sentenceCount = 0;
    int maxSentenceLength = 0;

    while (sentence!= NULL) {
        sentenceCount++;
        int sentenceLength = strlen(sentence);
        if (sentenceLength > maxSentenceLength) {
            maxSentenceLength = sentenceLength;
        }
        sentence = strtok(NULL, " \t\n\r");
    }

    summary->summary = (char*)malloc(sizeof(char) * (MAX_SUMMARY_LENGTH + 1));
    if (summary->summary == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free(summary->text);
        free(summary);
        return NULL;
    }

    for (int i = 0; i < sentenceCount; i++) {
        sentence = strtok(summary->text, " \t\n\r");
        if (sentence!= NULL) {
            int sentenceLength = strlen(sentence);
            if (sentenceLength > maxSentenceLength) {
                continue;
            } else if (i == sentenceCount - 1) {
                strcpy(summary->summary, sentence);
                break;
            } else {
                strcat(summary->summary, sentence);
                strcat(summary->summary, " ");
            }
        }
    }

    return summary;
}

int main() {
    char input[100];
    printf("Enter a text to generate summary: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // remove trailing newline character

    Summary* summary = generateSummary(input);
    if (summary!= NULL) {
        printf("Summary:\n%s\n", summary->summary);
        free(summary->text);
        free(summary->summary);
        free(summary);
    }

    return 0;
}