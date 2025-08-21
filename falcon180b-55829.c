//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCES 1000
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int numWords;
} Sentence;

Sentence sentences[MAX_SENTENCES];
int numSentences = 0;

void addWord(char* word) {
    for (int i = 0; i < numSentences; i++) {
        for (int j = 0; j < sentences[i].numWords; j++) {
            if (strcmp(word, sentences[i].words[j].word) == 0) {
                sentences[i].words[j].count++;
                return;
            }
        }
    }
    Word newWord = {word, 1};
    sentences[numSentences].words[sentences[numSentences].numWords++] = newWord;
    numSentences++;
}

void printSentence(int sentenceIndex) {
    printf("Sentence %d:\n", sentenceIndex + 1);
    for (int i = 0; i < sentences[sentenceIndex].numWords; i++) {
        printf("%s: %d\n", sentences[sentenceIndex].words[i].word, sentences[sentenceIndex].words[i].count);
    }
}

void printAllSentences() {
    for (int i = 0; i < numSentences; i++) {
        printSentence(i);
    }
}

int main() {
    char sentence[1000];
    while (fgets(sentence, sizeof(sentence), stdin)!= NULL) {
        char* token = strtok(sentence, ",.?!;:");
        while (token!= NULL) {
            addWord(token);
            token = strtok(NULL, ",.?!;:");
        }
    }
    printAllSentences();
    return 0;
}