//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void printWordFrequency(WordFrequency *wordFrequency, int numWords) {
    printf("Word\tFrequency\n");
    qsort(wordFrequency, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequency[i].word, wordFrequency[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    int numWords = 0;
    WordFrequency wordFrequency[MAX_WORDS];

    // Open the file for reading
    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Initialize all word frequencies to zero
    for (int i = 0; i < MAX_WORDS; i++) {
        wordFrequency[i].count = 0;
    }

    // Read the file line by line
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Convert the line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            // Increment the word frequency count
            for (int i = 0; i < numWords; i++) {
                if (strcmp(word, wordFrequency[i].word) == 0) {
                    wordFrequency[i].count++;
                    break;
                }
            }

            // Add the word to the frequency list if it does not exist
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                exit(1);
            }
            strcpy(wordFrequency[numWords].word, word);
            wordFrequency[numWords].count = 1;
            numWords++;

            word = strtok(NULL, ",.!?;:");
        }
    }

    // Close the file
    fclose(file);

    // Sort the words by frequency
    qsort(wordFrequency, numWords, sizeof(WordFrequency), compareWords);

    // Print the word frequency table
    printWordFrequency(wordFrequency, numWords);

    return 0;
}