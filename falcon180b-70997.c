//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define MAX_WORD_SIZE 50

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main() {
    char input[MAX_SIZE];
    char word[MAX_WORD_SIZE];
    WordCount wordCounts[MAX_SIZE];
    int numWords = 0;
    int i, j;

    printf("Enter text to analyze: ");
    fgets(input, MAX_SIZE, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Tokenize input into words
    char *token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        // Convert word to lowercase
        for (i = 0; i < strlen(token); i++) {
            if (isalpha(token[i])) {
                token[i] = tolower(token[i]);
            }
        }

        // Check if word is already in wordCounts array
        for (j = 0; j < numWords; j++) {
            if (strcmp(wordCounts[j].word, token) == 0) {
                // Word already exists, increment count
                wordCounts[j].count++;
                break;
            }
        }

        // Word not found, add to array
        if (j == numWords) {
            strcpy(wordCounts[numWords].word, token);
            wordCounts[numWords].count = 1;
            numWords++;
        }

        // Get next word
        token = strtok(NULL, ",.?!;:");
    }

    // Sort words by frequency
    for (i = 0; i < numWords - 1; i++) {
        for (j = i + 1; j < numWords; j++) {
            if (wordCounts[j].count > wordCounts[i].count) {
                WordCount temp = wordCounts[i];
                wordCounts[i] = wordCounts[j];
                wordCounts[j] = temp;
            }
        }
    }

    // Print word frequencies
    printf("Word frequencies:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}