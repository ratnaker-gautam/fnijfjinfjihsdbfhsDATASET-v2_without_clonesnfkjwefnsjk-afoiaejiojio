//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH_MAX 100

typedef struct {
    char word[WORD_LENGTH_MAX];
    int count;
} WordFrequency;

int numWords = 0;
WordFrequency words[MAX_WORDS];

void initializeWords() {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

void addWord(char *word) {
    for (int i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (numWords >= MAX_WORDS) {
        printf("Too many words! Increase MAX_WORDS.\n");
        exit(1);
    }
    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

void printWords() {
    printf("Words:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }
}

int main() {
    initializeWords();
    char text[100000];
    char word[WORD_LENGTH_MAX];
    int wordLength = 0;
    char prevChar = '\0';
    char currentChar;
    int inWord = 0;
    while (fgets(text, sizeof(text), stdin)!= NULL) {
        for (int i = 0; i < strlen(text); i++) {
            currentChar = tolower(text[i]);
            if (isalpha(currentChar)) {
                if (inWord == 0) {
                    inWord = 1;
                    strcpy(word, "");
                    wordLength = 0;
                }
                strncat(word, &currentChar, 1);
                wordLength++;
            } else {
                if (inWord == 1) {
                    inWord = 0;
                    addWord(word);
                    wordLength = 0;
                }
            }
            if (wordLength >= WORD_LENGTH_MAX) {
                printf("Word too long!\n");
                exit(1);
            }
        }
    }
    if (inWord == 1) {
        addWord(word);
    }
    printWords();
    return 0;
}