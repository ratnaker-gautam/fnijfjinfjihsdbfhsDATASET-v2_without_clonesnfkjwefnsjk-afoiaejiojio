//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    char inputString[10000];
    char *token;
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;
    int i;
    double totalWords = 0;

    printf("Enter a string to analyze: ");
    fgets(inputString, sizeof(inputString), stdin);
    inputString[strcspn(inputString, "\n")] = '\0';

    // Tokenize input string
    token = strtok(inputString, ",.!?;:\"'");
    while (token!= NULL) {
        // Convert token to lowercase
        for (i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }
        // Check if token is already in wordFrequencies array
        WordFrequency *existingWord = bsearch(token, wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
        if (existingWord!= NULL) {
            existingWord->frequency++;
        } else {
            // Add new word to array
            strcpy(wordFrequencies[numWords].word, token);
            wordFrequencies[numWords].frequency = 1;
            numWords++;
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }
        }
        totalWords++;
        token = strtok(NULL, ",.!?;:\"'");
    }

    // Sort wordFrequencies array by frequency
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    // Print results
    printf("Total words: %d\n", totalWords);
    printf("Top 10 most frequent words:\n");
    for (i = 0; i < numWords && i < 10; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    return 0;
}