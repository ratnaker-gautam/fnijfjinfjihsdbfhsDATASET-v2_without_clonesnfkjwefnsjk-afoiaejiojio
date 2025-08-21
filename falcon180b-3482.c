//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 10000

// Structure to store word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function to compare two words (case insensitive)
int compareWords(const void *a, const void *b) {
    char *word1 = *(char **)a;
    char *word2 = *(char **)b;

    while (*word1 && *word2) {
        if (tolower(*word1)!= tolower(*word2)) {
            return tolower(*word1) - tolower(*word2);
        }
        word1++;
        word2++;
    }

    if (*word1 == 0 && *word2!= 0) {
        return -1;
    } else if (*word2 == 0 && *word1!= 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print word frequencies in descending order
void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\t\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t\t%d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE *inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordFrequency wordFrequencies[MAX_WORD_COUNT];

    // Open input file
    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read input file and count word frequencies
    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            strcpy(word, token);

            // Convert word to lowercase and remove non-alphabetic characters
            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                } else {
                    word[i] = tolower(word[i]);
                }
            }

            int wordIndex = 0;

            // Check if word already exists in wordFrequencies array
            while (wordFrequencies[wordIndex].word[0]!= '\0' && strcmp(word, wordFrequencies[wordIndex].word)!= 0) {
                wordIndex++;
            }

            // If word does not exist, add it to the array
            if (wordFrequencies[wordIndex].word[0] == '\0') {
                strcpy(wordFrequencies[wordIndex].word, word);
                wordFrequencies[wordIndex].frequency = 1;
            } else {
                // If word exists, increment its frequency
                wordFrequencies[wordIndex].frequency++;
            }

            wordCount++;
            wordIndex++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    // Print word frequencies in descending order
    printWordFrequencies(wordFrequencies, wordCount);

    return 0;
}