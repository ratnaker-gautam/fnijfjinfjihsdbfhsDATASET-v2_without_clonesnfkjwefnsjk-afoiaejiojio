//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char* text;
    int length;
} Sentence;

Sentence* createSentence(char* text, int length) {
    Sentence* sentence = (Sentence*) malloc(sizeof(Sentence));
    sentence->text = strdup(text);
    sentence->length = length;
    return sentence;
}

void destroySentence(Sentence* sentence) {
    free(sentence->text);
    free(sentence);
}

int compareSentences(const void* a, const void* b) {
    Sentence* sentenceA = *(Sentence**)a;
    Sentence* sentenceB = *(Sentence**)b;

    if (sentenceA->length > sentenceB->length) {
        return -1;
    } else if (sentenceA->length < sentenceB->length) {
        return 1;
    } else {
        return 0;
    }
}

void printSentence(Sentence* sentence) {
    printf("%s\n", sentence->text);
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    Sentence* sentences[MAX_SENTENCES];
    int numSentences = 0;

    char buffer[MAX_SENTENCE_LENGTH];
    while (fgets(buffer, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        int length = strlen(buffer);
        if (length < MIN_SENTENCE_LENGTH) {
            continue;
        }

        Sentence* sentence = createSentence(buffer, length);
        sentences[numSentences++] = sentence;

        if (numSentences >= MAX_SENTENCES) {
            break;
        }
    }

    fclose(inputFile);

    qsort(sentences, numSentences, sizeof(Sentence*), compareSentences);

    for (int i = 0; i < numSentences; i++) {
        printSentence(sentences[i]);
    }

    for (int i = 0; i < numSentences; i++) {
        destroySentence(sentences[i]);
    }

    return 0;
}