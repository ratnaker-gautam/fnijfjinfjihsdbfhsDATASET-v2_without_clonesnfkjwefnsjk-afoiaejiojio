//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 50

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

void generateRandomTheory(char *theory) {
    srand(time(NULL));
    int sentenceLength = rand() % MAX_SENTENCE_LENGTH + 1;
    int numWords = rand() % MAX_WORDS + 1;

    char *words[MAX_WORDS];
    int frequencies[MAX_WORDS];
    int totalFrequency = 0;

    memset(words, 0, sizeof(words));
    memset(frequencies, 0, sizeof(frequencies));

    int i;
    for (i = 0; i < numWords; i++) {
        int wordLength = rand() % MAX_WORD_LENGTH + 1;
        char word[MAX_WORD_LENGTH];
        memset(word, 0, sizeof(word));

        int j;
        for (j = 0; j < wordLength; j++) {
            word[j] = rand() % 26 + 'a';
        }

        int frequency = rand() % 100 + 1;
        totalFrequency += frequency;

        strcpy(words[i], word);
        frequencies[i] = frequency;
    }

    int currentFrequency = 0;
    for (i = 0; i < sentenceLength; i++) {
        if (currentFrequency >= totalFrequency) {
            break;
        }

        int wordIndex = rand() % numWords;
        strcat(theory, words[wordIndex]);
        currentFrequency += frequencies[wordIndex];
    }

    theory[strlen(theory) - 1] = '\0';
}

int main() {
    char theory[MAX_SENTENCE_LENGTH];
    generateRandomTheory(theory);

    printf("Random Conspiracy Theory: %s\n", theory);

    return 0;
}