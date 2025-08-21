//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    int numWords;
    WordFrequency words[MAX_SENTENCE_LENGTH];
} Sentence;

void initializeSentence(Sentence* sentence) {
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        strcpy(sentence->words[i].word, "");
        sentence->words[i].frequency = 0;
    }
    sentence->numWords = 0;
}

void addWord(Sentence* sentence, char* word) {
    for (int i = 0; i < sentence->numWords; i++) {
        if (strcmp(sentence->words[i].word, word) == 0) {
            sentence->words[i].frequency++;
            return;
        }
    }
    if (sentence->numWords >= MAX_SENTENCE_LENGTH) {
        printf("Error: maximum number of words reached.\n");
        exit(1);
    }
    strcpy(sentence->words[sentence->numWords].word, word);
    sentence->words[sentence->numWords].frequency = 1;
    sentence->numWords++;
}

void printSentence(Sentence* sentence) {
    for (int i = 0; i < sentence->numWords; i++) {
        printf("%s (%d)\n", sentence->words[i].word, sentence->words[i].frequency);
    }
}

int main() {
    Sentence sentence;
    initializeSentence(&sentence);

    char input[MAX_WORD_LENGTH];
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        char* word = strtok(input, " \n\r\t,.?!;");
        while (word!= NULL) {
            addWord(&sentence, word);
            word = strtok(NULL, " \n\r\t,.?!;");
        }
    }

    printSentence(&sentence);

    return 0;
}