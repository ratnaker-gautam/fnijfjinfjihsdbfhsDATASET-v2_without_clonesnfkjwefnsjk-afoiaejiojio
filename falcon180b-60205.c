//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    WordCount* wordA = (WordCount*)a;
    WordCount* wordB = (WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[MAX_WORD_LEN];
    char buffer[MAX_WORD_LEN];
    char* word;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    printf("Enter a string to count word frequencies:\n");
    fgets(input, MAX_WORD_LEN, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to lowercase
    for (int i = 0; i < strlen(input); i++) {
        input[i] = tolower(input[i]);
    }

    // Tokenize input string
    word = strtok(input, " ");
    while (word!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many unique words.\n");
            return 1;
        }

        // Check if word is already in the array
        int found = 0;
        for (int i = 0; i < numWords; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                found = 1;
                break;
            }
        }

        // Add new word to array
        if (!found) {
            strcpy(wordCounts[numWords].word, word);
            wordCounts[numWords].count = 1;
            numWords++;
        }

        word = strtok(NULL, " ");
    }

    // Sort words by frequency
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    // Print word frequencies
    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}