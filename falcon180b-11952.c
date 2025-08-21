//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int numSentences;
} Text;

void addSentence(Text* text, char* sentence) {
    if (text->numSentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(sentence);
    if (length >= MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence too long.\n");
        return;
    }

    strcpy(text->sentences[text->numSentences].text, sentence);
    text->sentences[text->numSentences].length = length;
    text->numSentences++;
}

void printSentences(Text* text) {
    for (int i = 0; i < text->numSentences; i++) {
        printf("%s\n", text->sentences[i].text);
    }
}

void summarize(Text* text, int numSentences) {
    if (numSentences > text->numSentences) {
        printf("Error: Cannot summarize to more sentences than in the text.\n");
        return;
    }

    int totalLength = 0;
    for (int i = 0; i < text->numSentences; i++) {
        totalLength += text->sentences[i].length;
    }

    int avgLength = totalLength / text->numSentences;
    int numToKeep = avgLength * numSentences;

    int keptLength = 0;
    for (int i = 0; i < text->numSentences; i++) {
        if (keptLength >= numToKeep) {
            break;
        }

        printf("%s ", text->sentences[i].text);
        keptLength += text->sentences[i].length;
    }

    printf("\n");
}

int main() {
    Text text;
    text.numSentences = 0;

    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        if (sentence[strlen(sentence) - 1] == '\n') {
            sentence[strlen(sentence) - 1] = '\0';
        }

        addSentence(&text, sentence);
    }

    int numSentences;
    printf("Enter the number of sentences to keep in the summary: ");
    scanf("%d", &numSentences);

    summarize(&text, numSentences);

    return 0;
}