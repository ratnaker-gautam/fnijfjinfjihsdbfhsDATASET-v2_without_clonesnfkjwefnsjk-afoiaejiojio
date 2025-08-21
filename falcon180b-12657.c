//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = (const WordFrequency *)a;
    const WordFrequency *wordB = (const WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    char inputText[100000];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    printf("Enter a text to analyze: ");
    fgets(inputText, sizeof(inputText), stdin);

    char *token = strtok(inputText, ",.?!;:");
    while (token!= NULL) {
        wordLength = strlen(token);

        if (wordLength > MAX_WORD_LENGTH) {
            wordLength = MAX_WORD_LENGTH;
        }

        strncpy(word, token, wordLength);
        word[wordLength] = '\0';

        int found = 0;
        for (int i = 0; i < numWords; i++) {
            if (strcmp(wordFrequencies[i].word, word) == 0) {
                wordFrequencies[i].count++;
                found = 1;
                break;
            }
        }

        if (!found) {
            strcpy(wordFrequencies[numWords].word, word);
            wordFrequencies[numWords].count = 1;
            numWords++;

            if (numWords >= MAX_WORDS) {
                break;
            }
        }

        token = strtok(NULL, ",.?!;:");
    }

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}