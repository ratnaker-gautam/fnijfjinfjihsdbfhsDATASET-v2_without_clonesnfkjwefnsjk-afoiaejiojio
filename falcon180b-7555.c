//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: single-threaded
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

bool isValidWord(char* word) {
    int i = 0;
    while (word[i]!= '\0') {
        if (!isalpha(word[i])) {
            return false;
        }
        i++;
    }
    return true;
}

void readWordsFromFile(FILE* file, WordFrequency* wordFrequencies, int numWords) {
    char word[MAX_WORD_LENGTH];
    while (numWords > 0 && fscanf(file, "%s", word) == 1) {
        if (isValidWord(word)) {
            int index = 0;
            while (index < numWords && strcmp(word, wordFrequencies[index].word)!= 0) {
                index++;
            }
            if (index == numWords) {
                strcpy(wordFrequencies[numWords - 1].word, word);
                wordFrequencies[numWords - 1].frequency = 1;
                numWords++;
            } else {
                wordFrequencies[index].frequency++;
            }
        }
    }
}

void sortWordsByFrequency(WordFrequency* wordFrequencies, int numWords) {
    for (int i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (wordFrequencies[j].frequency > wordFrequencies[i].frequency) {
                WordFrequency temp = wordFrequencies[i];
                wordFrequencies[i] = wordFrequencies[j];
                wordFrequencies[j] = temp;
            }
        }
    }
}

void printWordFrequency(WordFrequency* wordFrequencies, int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE* file;
    WordFrequency wordFrequencies[MAX_NUM_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    readWordsFromFile(file, wordFrequencies, numWords);

    sortWordsByFrequency(wordFrequencies, numWords);

    printWordFrequency(wordFrequencies, numWords);

    fclose(file);

    return 0;
}