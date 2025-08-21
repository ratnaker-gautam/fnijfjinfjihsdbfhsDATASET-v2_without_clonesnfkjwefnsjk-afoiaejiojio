//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordCountA = a;
    const WordCount* wordCountB = b;

    return strcmp(wordCountA->word, wordCountB->word);
}

int main() {
    FILE* inputFile;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    // Read input file
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Convert line to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Split line into words
        char* token = strtok(line, " \t\n\r\f\v.,!?;:\"'");
        while (token!= NULL) {
            // Check if word is already in array
            bool found = false;
            for (i = 0; i < numWords; i++) {
                if (strcmp(wordCounts[i].word, token) == 0) {
                    wordCounts[i].count++;
                    found = true;
                    break;
                }
            }

            // Add word to array if not found
            if (!found) {
                strcpy(wordCounts[numWords].word, token);
                wordCounts[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, " \t\n\r\f\v.,!?;:\"'");
        }
    }

    // Sort array by word
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    // Print results
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    // Close input file
    fclose(inputFile);

    return 0;
}