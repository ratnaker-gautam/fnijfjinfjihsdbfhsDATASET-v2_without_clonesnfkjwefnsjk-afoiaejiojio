//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void initializeWordFrequencies(WordFrequency* wordFrequencies) {
    for (int i = 0; i < MAX_WORDS; i++) {
        wordFrequencies[i].frequency = 0;
    }
}

int compareWords(const void* a, const void* b) {
    const char* wordA = *(const char**)a;
    const char* wordB = *(const char**)b;

    return strcmp(wordA, wordB);
}

void countWordFrequencies(char* text, WordFrequency* wordFrequencies) {
    char* word = strtok(text, ",.?!;:\"'");

    while (word!= NULL) {
        word[strcspn(word, ",.?!;:\"'")] = '\0'; // remove any punctuation at the end of the word

        int wordIndex = 0;
        while (wordFrequencies[wordIndex].frequency > 0 && strcmp(wordFrequencies[wordIndex].word, word)!= 0) {
            wordIndex++;
        }

        if (wordFrequencies[wordIndex].frequency == 0) {
            strcpy(wordFrequencies[wordIndex].word, word);
            wordFrequencies[wordIndex].frequency = 1;
        } else {
            wordFrequencies[wordIndex].frequency++;
        }

        word = strtok(NULL, ",.?!;:\"'");
    }
}

void printWordFrequencies(WordFrequency* wordFrequencies) {
    qsort(wordFrequencies, MAX_WORDS, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < MAX_WORDS && wordFrequencies[i].frequency > 0; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    char text[10000];
    printf("Enter a block of text: ");
    fgets(text, sizeof(text), stdin);

    WordFrequency wordFrequencies[MAX_WORDS];
    initializeWordFrequencies(wordFrequencies);
    countWordFrequencies(text, wordFrequencies);
    printWordFrequencies(wordFrequencies);

    return 0;
}