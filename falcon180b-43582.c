//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    char inputText[1000000];
    char word[MAX_WORD_LENGTH];
    int wordLength, i, j, k;
    bool isReadingWord = false;
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    printf("Enter a text to summarize:\n");
    fgets(inputText, sizeof(inputText), stdin);

    for (i = 0; i < strlen(inputText); i++) {
        if (isalpha(inputText[i])) {
            isReadingWord = true;
            word[0] = inputText[i];
            wordLength = 1;
        } else if (isReadingWord) {
            isReadingWord = false;
            word[wordLength] = '\0';
            wordLength++;
        }
    }

    if (isReadingWord) {
        word[wordLength] = '\0';
        wordLength++;
    }

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    printf("Top 10 most frequent words:\n");
    for (i = 0; i < 10 && i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    return 0;
}