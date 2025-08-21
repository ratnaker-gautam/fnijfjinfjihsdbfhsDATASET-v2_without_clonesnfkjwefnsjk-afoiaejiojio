//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

WordFrequency *wordFrequencyTable;
int numWords;

bool isValidChar(char c) {
    return isalpha(c) || isdigit(c);
}

bool compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return strcmp(wordA->word, wordB->word) < 0;
}

void countWords(char *text) {
    char *word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        int length = strlen(word);
        if (length > 0 && length <= MAX_WORD_LENGTH) {
            WordFrequency *wordFrequency = bsearch(word, wordFrequencyTable, numWords, sizeof(WordFrequency), compareWords);
            if (wordFrequency == NULL) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }
                wordFrequencyTable[numWords++] = (WordFrequency){.word = word,.count = 1 };
            } else {
                wordFrequency->count++;
            }
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void printWordFrequencyTable() {
    qsort(wordFrequencyTable, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencyTable[i].word, wordFrequencyTable[i].count);
    }
}

int main() {
    char text[MAX_WORD_LENGTH * 1000];
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';
    countWords(text);
    printWordFrequencyTable();
    return 0;
}