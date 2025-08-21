//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = (const WordFrequency *) a;
    const WordFrequency *wordB = (const WordFrequency *) b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    // Open input file
    inputFile = fopen("post-apocalyptic-text.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read input file line by line
    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            // Convert token to lowercase
            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Check if word is already in the array
            int wordIndex = -1;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(wordFrequencies[i].word, word) == 0) {
                    wordIndex = i;
                    break;
                }
            }

            // If word is not in the array, add it
            if (wordIndex == -1) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: maximum number of words (%d) exceeded.\n", MAX_WORDS);
                    return 1;
                }
                strcpy(wordFrequencies[numWords].word, word);
                wordFrequencies[numWords].frequency = 1;
                numWords++;
            } else {
                // Increment frequency of existing word
                wordFrequencies[wordIndex].frequency++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    // Sort words by frequency
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    // Print word frequency
    printf("Word Frequency:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    // Close input file
    fclose(inputFile);
    return 0;
}