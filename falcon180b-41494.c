//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 80
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
int sentenceCount = 0;

void addSentence(char* sentence) {
    strcpy(sentences[sentenceCount], sentence);
    sentenceCount++;
}

void summarize() {
    int i, j;
    char summary[MAX_SENTENCE_LENGTH];
    strcpy(summary, "");

    for (i = 0; i < sentenceCount; i++) {
        if (strlen(sentences[i]) >= MIN_SENTENCE_LENGTH) {
            strcat(summary, sentences[i]);
            strcat(summary, " ");
        }
    }

    printf("Summary:\n%s\n", summary);
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    char* token;

    printf("Enter sentences (type 'done' when finished):\n");

    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        token = strtok(input, " ");

        while (token!= NULL) {
            if (strlen(token) >= MIN_SENTENCE_LENGTH) {
                addSentence(token);
            }
            token = strtok(NULL, " ");
        }
    }

    summarize();

    return 0;
}