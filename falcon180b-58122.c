//Falcon-180B DATASET v1.0 Category: Text processing ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char *token;
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    // Open the input file
    inputFile = fopen("input.txt", "r");

    // Check if the file was opened successfully
    if (inputFile == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        // Convert the line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line
        token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            // Check if we have reached the maximum number of words
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            // Check if the word is already in the array
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].frequency++;
                    found = 1;
                    break;
                }
            }

            // Add the word to the array if it is not already there
            if (!found) {
                strcpy(words[numWords].word, token);
                words[numWords].frequency = 1;
                numWords++;
            }

            token = strtok(NULL, ",.!?;:");
        }
    }

    // Sort the words by frequency
    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    // Print the word frequencies
    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    // Close the input file
    fclose(inputFile);

    return 0;
}