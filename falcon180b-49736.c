//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char *text, WordFrequency *wordFrequencies) {
    char *word;
    int wordLength;
    int i = 0;

    while ((word = strtok(text, " \t\n\r\f\v"))!= NULL) {
        wordLength = strlen(word);
        if (wordLength > MAX_WORD_LENGTH) {
            wordLength = MAX_WORD_LENGTH;
        }

        strncpy(wordFrequencies[i].word, word, wordLength);
        wordFrequencies[i].word[wordLength] = '\0';
        wordFrequencies[i].frequency++;
        i++;

        if (i >= MAX_WORDS) {
            break;
        }
    }
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    char text[100000];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    printf("Enter some text:\n");
    fgets(text, sizeof(text), stdin);

    countWords(text, wordFrequencies);
    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}