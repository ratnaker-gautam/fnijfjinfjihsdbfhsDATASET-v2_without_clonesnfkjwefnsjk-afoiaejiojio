//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    srand(time(NULL)); // Seed the random number generator with the current time

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                fclose(inputFile);
                return 1;
            }
            strcpy(words[numWords].word, token);
            words[numWords].count = 1; // Initialize the word count to 1
            numWords++;
            token = strtok(NULL, " ");
        }
    }

    fclose(inputFile);

    // Shuffle the word array to randomize the order
    for (i = 0; i < numWords; i++) {
        int j = rand() % numWords;
        WordFrequency temp = words[i];
        words[i] = words[j];
        words[j] = temp;
    }

    // Print the word frequencies
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}