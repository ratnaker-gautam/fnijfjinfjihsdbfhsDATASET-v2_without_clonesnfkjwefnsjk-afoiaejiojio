//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5
#define MAX_WORDS_IN_SUMMARY 10

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int numSentences;
} Document;

void addSentence(Document* doc, char* sentence) {
    if (doc->numSentences >= MAX_SENTENCES) {
        printf("Error: document has reached maximum number of sentences.\n");
        return;
    }

    doc->sentences[doc->numSentences].length = strlen(sentence);
    strcpy(doc->sentences[doc->numSentences].text, sentence);

    doc->numSentences++;
}

void createSummary(Document* doc, char* summary, int maxWords) {
    int i, j, numWords = 0;
    char* words[MAX_WORDS_IN_SUMMARY];

    for (i = 0; i < doc->numSentences; i++) {
        char* sentence = doc->sentences[i].text;
        int sentenceLength = doc->sentences[i].length;

        for (j = 0; j < sentenceLength; j++) {
            if (isspace(sentence[j])) {
                sentence[j] = '\0';
            }
        }

        char* token = strtok(sentence, " ");
        while (token!= NULL) {
            if (numWords >= maxWords) {
                break;
            }

            words[numWords] = token;
            numWords++;

            token = strtok(NULL, " ");
        }
    }

    summary[0] = '\0';
    for (i = 0; i < numWords; i++) {
        strcat(summary, words[i]);
        if (i < numWords - 1) {
            strcat(summary, " ");
        }
    }
}

int main() {
    Document doc;
    char input[MAX_SENTENCE_LENGTH];
    char summary[MAX_WORDS_IN_SUMMARY * 2];

    printf("Enter sentences (type 'done' when finished):\n");

    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        if (strcmp(input, "done") == 0) {
            break;
        }

        addSentence(&doc, input);
    }

    createSummary(&doc, summary, MAX_WORDS_IN_SUMMARY);

    printf("Summary:\n%s\n", summary);

    return 0;
}