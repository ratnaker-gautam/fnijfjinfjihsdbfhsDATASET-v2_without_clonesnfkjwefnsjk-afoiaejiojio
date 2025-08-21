//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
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
    int length = strlen(sentence);
    if (text->numSentences >= MAX_SENTENCES - 1 || length >= MAX_SENTENCE_LENGTH - 1) {
        printf("Error: Text is too long.\n");
        exit(1);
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

void summarizeText(Text* text, int maxLength) {
    if (text->numSentences == 0) {
        printf("Error: Text is empty.\n");
        exit(1);
    }
    int totalLength = 0;
    int numSentences = 0;
    for (int i = 0; i < text->numSentences; i++) {
        totalLength += text->sentences[i].length;
        if (totalLength > maxLength) {
            break;
        }
        numSentences++;
    }
    printf("Summary:\n");
    for (int i = 0; i < numSentences; i++) {
        printf("%s\n", text->sentences[i].text);
    }
}

int main() {
    Text text;
    text.numSentences = 0;
    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        if (strlen(sentence) > 0 && sentence[strlen(sentence) - 1] == '\n') {
            sentence[strlen(sentence) - 1] = '\0';
        }
        addSentence(&text, sentence);
    }
    int maxLength;
    printf("Enter maximum summary length: ");
    scanf("%d", &maxLength);
    summarizeText(&text, maxLength);
    return 0;
}