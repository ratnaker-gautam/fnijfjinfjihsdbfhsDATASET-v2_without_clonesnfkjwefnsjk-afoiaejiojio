//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;
} Text;

void initializeText(Text* text) {
    text->num_sentences = 0;
}

int addSentence(Text* text, char* sentence) {
    if (text->num_sentences >= MAX_SENTENCES) {
        return -1;
    }

    Sentence newSentence;
    strncpy(newSentence.text, sentence, MAX_SENTENCE_LENGTH);
    newSentence.length = strlen(newSentence.text);

    text->sentences[text->num_sentences++] = newSentence;

    return 0;
}

void printSentences(Text* text) {
    for (int i = 0; i < text->num_sentences; i++) {
        printf("%s\n", text->sentences[i].text);
    }
}

int main() {
    Text inputText;
    initializeText(&inputText);

    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        int sentenceLength = strlen(sentence);
        if (sentenceLength < MIN_SENTENCE_LENGTH) {
            continue;
        }

        addSentence(&inputText, sentence);
    }

    fclose(inputFile);

    printSentences(&inputText);

    return 0;
}