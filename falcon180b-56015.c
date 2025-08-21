//Falcon-180B DATASET v1.0 Category: File handling ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFrequency[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read input file
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;:\"'");
        while (token!= NULL) {
            // Convert to lowercase and remove non-alphabetic characters
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                } else {
                    token[i] = tolower(token[i]);
                }
            }

            // Check if word is already in array
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(wordFrequency[i].word, token) == 0) {
                    wordFrequency[i].count++;
                    found = 1;
                    break;
                }
            }

            // Add new word to array
            if (!found) {
                strcpy(wordFrequency[numWords].word, token);
                wordFrequency[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, ",.?!;:\"'");
        }
    }

    // Close input file
    fclose(inputFile);

    // Sort words by frequency
    qsort(wordFrequency, numWords, sizeof(WordFrequency), compareWords);

    // Print word frequencies
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequency[i].word, wordFrequency[i].count);
    }

    return 0;
}