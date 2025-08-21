//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = a;
    const WordFrequency* wordB = b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency* frequencies, int numWords) {
    printf("Word\t\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t\t%d\n", frequencies[i].word, frequencies[i].count);
    }
}

int main() {
    char input[MAX_WORD_LEN];
    WordFrequency frequencies[MAX_WORDS];
    int numWords = 0;

    while (fgets(input, MAX_WORD_LEN, stdin)!= NULL) {
        char* word = strtok(input, ",.?!;:");

        while (word!= NULL) {
            int index = 0;
            while (index < numWords && strcmp(frequencies[index].word, word)!= 0) {
                index++;
            }

            if (index == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    return 1;
                }

                strcpy(frequencies[numWords].word, word);
                frequencies[numWords].count = 1;
                numWords++;
            } else {
                frequencies[index].count++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    qsort(frequencies, numWords, sizeof(WordFrequency), compareWords);
    printWordFrequencies(frequencies, numWords);

    return 0;
}