//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUMBER_OF_WORDS 100000

// A structure to represent a word
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

// A function to compare two words
int compareWords(const void *a, const void *b) {
    Word *wordA = (Word *)a;
    Word *wordB = (Word *)b;

    return strcmp(wordA->word, wordB->word);
}

// A function to count the frequency of each word
void countWords(char *text, Word *words, int numWords) {
    char *word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        int i = 0;
        while (i < numWords && strcmp(words[i].word, word)!= 0) {
            i++;
        }
        if (i == numWords) {
            strcpy(words[numWords - 1].word, word);
            words[numWords - 1].frequency = 1;
            numWords++;
        } else {
            words[i].frequency++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

// A function to print the word frequency table
void printWordFrequencyTable(Word *words, int numWords) {
    qsort(words, numWords, sizeof(Word), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    char text[1000000];
    printf("Enter the text: ");
    fgets(text, sizeof(text), stdin);

    Word words[MAX_NUMBER_OF_WORDS];
    countWords(text, words, 0);

    int numWords = 0;
    while (numWords < MAX_NUMBER_OF_WORDS && strcmp(words[numWords].word, "")!= 0) {
        numWords++;
    }

    printWordFrequencyTable(words, numWords);

    return 0;
}