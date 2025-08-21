//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

struct WordFrequency {
    char word[MAX_WORD_LEN];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct WordFrequency *wordA = (struct WordFrequency *)a;
    struct WordFrequency *wordB = (struct WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char *text, struct WordFrequency *wordFrequencies, int numWords) {
    char *word = strtok(text, ",.?!;:");
    while (word!= NULL && numWords > 0) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, wordFrequencies[i].word) == 0) {
                wordFrequencies[i].frequency++;
                break;
            }
        }
        if (i == numWords) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }
            strncpy(wordFrequencies[numWords].word, word, MAX_WORD_LEN);
            wordFrequencies[numWords].frequency = 1;
            numWords++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void printWordFrequencies(struct WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(struct WordFrequency), compareWords);

    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    char text[100000];
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);

    int numWords = 0;
    struct WordFrequency wordFrequencies[MAX_WORDS];

    countWords(text, wordFrequencies, numWords);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}