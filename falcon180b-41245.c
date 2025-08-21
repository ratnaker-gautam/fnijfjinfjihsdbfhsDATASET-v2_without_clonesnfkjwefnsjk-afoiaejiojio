//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;
    return strcmp(wordA->word, wordB->word);
}

void printWordFrequency(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *token;
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;
    int totalWords = 0;

    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        totalWords++;
        token = strtok(input, ",.?!;:");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                exit(1);
            }
            int wordLength = strlen(token);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Error: Word length exceeded.\n");
                exit(1);
            }
            strcpy(wordFrequencies[numWords].word, token);
            wordFrequencies[numWords].frequency = 1;
            numWords++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    printWordFrequency(wordFrequencies, numWords);
    printf("Total words: %d\n", totalWords);

    return 0;
}