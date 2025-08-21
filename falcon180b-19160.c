//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void addWord(WordCount* wordCounts, int numWords, char* word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }
    if (numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(wordCounts[numWords].word, word);
    wordCounts[numWords].count = 1;
    numWords++;
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int inWord = 0;
    int wordLength = 0;

    while (fgets(line, MAX_WORD_LENGTH, stdin)!= NULL) {
        int i;
        for (i = 0; i < strlen(line); i++) {
            if (isspace(line[i])) {
                if (inWord) {
                    inWord = 0;
                    word[wordLength] = '\0';
                    addWord(wordCounts, numWords, word);
                }
            } else {
                if (!inWord) {
                    inWord = 1;
                    strcpy(word, "");
                    wordLength = 0;
                }
                strncat(word, &line[i], 1);
                wordLength++;
            }
        }
        if (inWord) {
            word[wordLength] = '\0';
            addWord(wordCounts, numWords, word);
        }
    }

    printWordCounts(wordCounts, numWords);

    return 0;
}