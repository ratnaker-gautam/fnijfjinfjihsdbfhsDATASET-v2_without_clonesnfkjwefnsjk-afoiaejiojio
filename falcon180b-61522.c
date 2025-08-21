//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MAX_WORDS_IN_SENTENCE 20

typedef struct {
    char words[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int numSentences;
} Text;

void addSentence(Text* text, char* sentence) {
    int i;
    for (i = 0; i < text->numSentences; i++) {
        if (strcmp(text->sentences[i].words, sentence) == 0) {
            return;
        }
    }
    strcpy(text->sentences[text->numSentences].words, sentence);
    text->sentences[text->numSentences].length = strlen(sentence);
    text->numSentences++;
}

void printSentences(Text* text) {
    int i;
    for (i = 0; i < text->numSentences; i++) {
        printf("%s\n", text->sentences[i].words);
    }
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    Text text = {0};

    printf("Enter text: ");
    fgets(input, MAX_SENTENCE_LENGTH, stdin);

    char* token = strtok(input, ".?!");
    while (token!= NULL) {
        if (text.numSentences >= MAX_SENTENCES) {
            printf("Maximum number of sentences reached.\n");
            break;
        }
        addSentence(&text, token);
        token = strtok(NULL, ".?!");
    }

    printSentences(&text);

    return 0;
}