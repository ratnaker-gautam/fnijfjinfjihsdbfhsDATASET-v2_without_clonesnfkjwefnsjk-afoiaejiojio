//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 10

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int numSentences;
} Text;

void addSentence(Text *text, char *sentence) {
    if (text->numSentences >= MAX_SENTENCES) {
        printf("ERROR: Maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(sentence);
    if (length < MIN_SENTENCE_LENGTH) {
        printf("ERROR: Sentence is too short.\n");
        return;
    }

    strcpy(text->sentences[text->numSentences].text, sentence);
    text->sentences[text->numSentences].length = length;
    text->numSentences++;
}

void printSentences(Text *text) {
    for (int i = 0; i < text->numSentences; i++) {
        printf("%s (%d characters)\n", text->sentences[i].text, text->sentences[i].length);
    }
}

int main() {
    Text text = {0};

    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        addSentence(&text, input);
    }

    printSentences(&text);

    return 0;
}