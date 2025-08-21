//Falcon-180B DATASET v1.0 Category: Data mining ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void generateRandomText(char* text, int length) {
    for (int i = 0; i < length; i++) {
        text[i] = rand() % 26 + 'a';
    }
    text[length] = '\0';
}

int compareWords(const void* a, const void* b) {
    const WordCount* wc1 = a;
    const WordCount* wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    srand(time(NULL));

    char text[MAX_WORDS * MAX_WORD_LENGTH];
    generateRandomText(text, MAX_WORDS * MAX_WORD_LENGTH);

    char* words = strtok(text, " ");
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    while (words!= NULL) {
        if (numWords >= MAX_WORDS) {
            break;
        }

        int wordLength = strlen(words);
        if (wordLength > MAX_WORD_LENGTH) {
            wordLength = MAX_WORD_LENGTH;
        }

        strncpy(wordCounts[numWords].word, words, wordLength);
        wordCounts[numWords].count = 1;
        numWords++;

        words = strtok(NULL, " ");
    }

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}