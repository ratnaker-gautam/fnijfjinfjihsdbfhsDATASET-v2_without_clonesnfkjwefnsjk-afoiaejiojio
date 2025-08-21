//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initializeWordFrequency(WordFrequency *wf) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(wf[i].word, "");
        wf[i].count = 0;
    }
}

bool isWordPresent(WordFrequency *wf, const char *word, int currentIndex) {
    for (int i = 0; i < currentIndex; i++) {
        if (strcmp(wf[i].word, word) == 0) {
            return true;
        }
    }
    return false;
}

int getWordIndex(WordFrequency *wf, const char *word, int currentIndex) {
    for (int i = 0; i < currentIndex; i++) {
        if (strcmp(wf[i].word, word) == 0) {
            return i;
        }
    }
    return -1; // Not found
}

void addWord(WordFrequency *wf, const char *word, int *currentIndex) {
    // Ensure we aren't exceeding MAX_WORDS
    if (*currentIndex >= MAX_WORDS) {
        fprintf(stderr, "Exceeded maximum words limit!\n");
        exit(EXIT_FAILURE);
    }

    // Copy the word to the array and set its count to 1
    strcpy(wf[*currentIndex].word, word);
    wf[*currentIndex].count = 1;
    (*currentIndex)++;
}

void increaseWordCount(WordFrequency *wf, int index) {
    wf[index].count++;
}

void printWordFrequencies(WordFrequency *wf, int currentIndex) {
    printf("Word Frequencies:\n");
    for (int i = 0; i < currentIndex; i++) {
        printf("%s: %d\n", wf[i].word, wf[i].count);
    }
}

bool isValidCharacter(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

void extractWordsFromText(const char *text, WordFrequency *wf, int *currentIndex) {
    char word[MAX_WORD_LENGTH];
    int wordLength = 0;

    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];

        if (isValidCharacter(c)) {
            // Build the word
            word[wordLength++] = c;
        } else {
            // Word ended; if we have a word, process it
            if (wordLength > 0) {
                word[wordLength] = '\0'; // Null-terminate the string
                if (isWordPresent(wf, word, *currentIndex)) {
                    int index = getWordIndex(wf, word, *currentIndex);
                    increaseWordCount(wf, index);
                } else {
                    addWord(wf, word, currentIndex);
                }
                wordLength = 0; // Reset for the next word
            }
        }
    }
    // Check for last word if any
    if (wordLength > 0) {
        word[wordLength] = '\0';
        if (isWordPresent(wf, word, *currentIndex)) {
            int index = getWordIndex(wf, word, *currentIndex);
            increaseWordCount(wf, index);
        } else {
            addWord(wf, word, currentIndex);
        }
    }
}

int main() {
    WordFrequency wf[MAX_WORDS];
    int currentIndex = 0;

    const char *text = "This is a paranoid program designed to count word frequencies in a text. "
                       "Every look at this text counts! Trust no one, as words can be everywhere. "
                       "Paranoia is the name of this game. Keep counting every word!";

    initializeWordFrequency(wf);
    extractWordsFromText(text, wf, &currentIndex);
    printWordFrequencies(wf, currentIndex);

    return 0;
}