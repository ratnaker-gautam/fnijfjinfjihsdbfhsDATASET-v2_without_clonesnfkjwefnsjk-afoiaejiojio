//Falcon-180B DATASET v1.0 Category: Text processing ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *inputFile;
    char inputBuffer[1000];
    char wordBuffer[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read input file
    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        char *token = strtok(inputBuffer, ",.?!;:");
        while (token!= NULL) {
            // Convert word to lowercase
            strcpy(wordBuffer, token);
            for (i = 0; i < strlen(wordBuffer); i++) {
                wordBuffer[i] = tolower(wordBuffer[i]);
            }

            // Check if word is already in wordCounts array
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(wordBuffer, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    found = 1;
                    break;
                }
            }

            // Add word to wordCounts array if not found
            if (!found) {
                strcpy(wordCounts[numWords].word, wordBuffer);
                wordCounts[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    // Close input file
    fclose(inputFile);

    // Sort wordCounts array by word
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    // Print word counts
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}