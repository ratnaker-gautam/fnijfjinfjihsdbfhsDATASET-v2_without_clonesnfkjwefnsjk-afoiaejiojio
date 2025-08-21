//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_LENGTH 1000
#define NUM_WORDS 10
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void generateRandomWords(Word words[], int numWords) {
    for (int i = 0; i < numWords; i++) {
        int wordLength = rand() % MAX_WORD_LENGTH + 1;
        for (int j = 0; j < wordLength; j++) {
            char letter = rand() % 26 + 'a';
            words[i].word[j] = letter;
        }
        words[i].length = wordLength;
    }
}

void sortWords(Word words[], int numWords) {
    for (int i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (words[i].length > words[j].length) {
                Word temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void printWords(Word words[], int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s (%d letters)\n", words[i].word, words[i].length);
    }
}

int main() {
    srand(time(NULL));
    Word words[NUM_WORDS];
    generateRandomWords(words, NUM_WORDS);
    sortWords(words, NUM_WORDS);
    printWords(words, NUM_WORDS);
    return 0;
}