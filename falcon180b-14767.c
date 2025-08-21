//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int numWords;
    WordFrequency words[MAX_NUM_WORDS];
} Sentence;

void initializeSentence(Sentence* sentence) {
    strcpy(sentence->sentence, "");
    sentence->numWords = 0;
}

void addWord(Sentence* sentence, char* word) {
    int i;
    for (i = 0; i < sentence->numWords; i++) {
        if (strcmp(sentence->words[i].word, word) == 0) {
            sentence->words[i].frequency++;
            return;
        }
    }
    if (sentence->numWords >= MAX_NUM_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(sentence->words[sentence->numWords].word, word);
    sentence->words[sentence->numWords].frequency = 1;
    sentence->numWords++;
}

void printSentence(Sentence* sentence) {
    int i;
    for (i = 0; i < sentence->numWords; i++) {
        printf("%s (%d)\n", sentence->words[i].word, sentence->words[i].frequency);
    }
}

int main() {
    FILE* inputFile;
    char inputBuffer[MAX_SENTENCE_LENGTH];
    Sentence sentence;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    initializeSentence(&sentence);

    while (fgets(inputBuffer, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        char* word = strtok(inputBuffer, ",.?!;:");
        while (word!= NULL) {
            addWord(&sentence, word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printSentence(&sentence);

    return 0;
}