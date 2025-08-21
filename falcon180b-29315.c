//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MAX_WORDS_PER_SENTENCE 20

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int numSentences;
} Document;

void addSentence(Document *doc, char *sentence) {
    if (doc->numSentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int i = 0;
    while (i < strlen(sentence)) {
        if (isspace(sentence[i])) {
            sentence[i] = '\0';
        }
        i++;
    }

    strcpy(doc->sentences[doc->numSentences].text, sentence);
    doc->sentences[doc->numSentences].length = strlen(sentence);
    doc->numSentences++;
}

void removePunctuation(char *sentence) {
    int i = 0;
    while (i < strlen(sentence)) {
        if (!isalnum(sentence[i])) {
            sentence[i] = '\0';
        }
        i++;
    }
}

void tokenize(Document *doc) {
    int i, j;
    for (i = 0; i < doc->numSentences; i++) {
        removePunctuation(doc->sentences[i].text);

        int numWords = 0;
        char *token = strtok(doc->sentences[i].text, " ");
        while (token!= NULL && numWords < MAX_WORDS_PER_SENTENCE) {
            strcpy(doc->sentences[i].text + strlen(doc->sentences[i].text), token);
            strcat(doc->sentences[i].text, " ");
            numWords++;
            token = strtok(NULL, " ");
        }
    }
}

void summarize(Document *doc, int numSentences) {
    int i;
    for (i = 0; i < numSentences; i++) {
        printf("%s\n", doc->sentences[i].text);
    }
}

int main() {
    Document doc;
    doc.numSentences = 0;

    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        addSentence(&doc, input);
    }

    tokenize(&doc);

    int numSentences;
    printf("Enter the number of sentences you want in the summary: ");
    scanf("%d", &numSentences);

    summarize(&doc, numSentences);

    return 0;
}