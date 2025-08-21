//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 30
#define NUM_SENTENCES 10
#define NUM_WORDS_PER_SENTENCE 5

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

void generateRandomSentence(char sentence[MAX_SENTENCE_LENGTH + 1], WordFrequency words[MAX_WORDS]) {
    int i, numWords = rand() % NUM_WORDS_PER_SENTENCE + 1;
    for (i = 0; i < numWords; i++) {
        int wordIndex = rand() % MAX_WORDS;
        strncat(sentence, words[wordIndex].word, strlen(words[wordIndex].word));
        if (i < numWords - 1) {
            strncat(sentence, " ", 1);
        }
    }
    strncat(sentence, ". ", 2);
}

int main() {
    srand(time(NULL));

    char *words[MAX_WORDS] = {"the", "quick", "brown", "fox", "jumped", "over", "the", "lazy", "dog", "cat", "sat", "on", "the", "mat", "and", "watched", "the", "world", "go", "by"};
    WordFrequency freqWords[MAX_WORDS];

    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        freqWords[i].word = words[i];
        freqWords[i].frequency = 0;
    }

    int numSentences = NUM_SENTENCES;
    while (numSentences-- > 0) {
        char sentence[MAX_SENTENCE_LENGTH + 1] = "";
        generateRandomSentence(sentence, freqWords);
        printf("%s\n", sentence);
        int wordIndex = rand() % MAX_WORDS;
        freqWords[wordIndex].frequency++;
    }

    for (i = 0; i < MAX_WORDS; i++) {
        printf("%s: %d\n", freqWords[i].word, freqWords[i].frequency);
    }

    return 0;
}