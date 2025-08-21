//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: innovative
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

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*) a;
    const WordFrequency* wordB = (const WordFrequency*) b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char* text, WordFrequency* words, int numWords) {
    char* token;
    char* word = strtok_r(text, ",.!?;:\"'", &token);

    while (word!= NULL && numWords > 0) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
                break;
            }
        }

        int found = 0;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].frequency++;
                found = 1;
                break;
            }
        }

        if (!found) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                return;
            }

            strcpy(words[numWords].word, word);
            words[numWords].frequency = 1;
            numWords++;
        }

        word = strtok_r(NULL, ",.!?;:\"'", &token);
    }
}

void printWords(WordFrequency* words, int numWords) {
    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    char text[100000];
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);

    int numWords = 0;
    WordFrequency words[MAX_WORDS];

    countWords(text, words, numWords);
    printWords(words, numWords);

    return 0;
}