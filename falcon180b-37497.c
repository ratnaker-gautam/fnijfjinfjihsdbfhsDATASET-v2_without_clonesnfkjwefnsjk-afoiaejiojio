//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 50000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    char* words[MAX_WORDS];
    int numWords = 0;
    WordFrequency frequencyTable[MAX_WORDS];

    printf("Enter a string: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    int length = strlen(input);
    char* token = strtok(input, " ");

    while (token!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }

        strcpy(word, token);
        words[numWords] = word;
        numWords++;

        token = strtok(NULL, " ");
    }

    // Sort the words
    qsort(words, numWords, sizeof(char*), compareWords);

    // Count the frequency of each word
    for (int i = 0; i < numWords; i++) {
        WordFrequency* wordFrequency = &frequencyTable[i];
        strcpy(wordFrequency->word, words[i]);
        wordFrequency->frequency = 1;

        for (int j = i + 1; j < numWords; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                wordFrequency->frequency++;
            }
        }
    }

    // Print the frequency table
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", frequencyTable[i].word, frequencyTable[i].frequency);
    }

    return 0;
}