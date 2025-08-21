//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char* text, WordFrequency* wordFrequencies) {
    char* word = strtok(text, ",.!?;:\"'");
    while (word!= NULL) {
        WordFrequency* foundWord = bsearch(word, wordFrequencies, MAX_WORDS, sizeof(WordFrequency), compareWords);
        if (foundWord == NULL) {
            if (wordFrequencies->frequency == MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                exit(1);
            }

            strncpy(wordFrequencies->word, word, MAX_WORD_LENGTH);
            wordFrequencies->frequency++;
            wordFrequencies++;
        } else {
            foundWord->frequency++;
        }

        word = strtok(NULL, ",.!?;:\"'");
    }
}

void printWordFrequencies(WordFrequency* wordFrequencies, int numWords) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    char text[1000000];
    printf("Enter a text: ");
    fgets(text, sizeof(text), stdin);

    WordFrequency wordFrequencies[MAX_WORDS];
    countWords(text, wordFrequencies);

    int numWords = 0;
    for (int i = 0; i < MAX_WORDS && wordFrequencies[i].frequency > 0; i++) {
        numWords++;
    }

    printf("Total words: %d\n", numWords);
    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}