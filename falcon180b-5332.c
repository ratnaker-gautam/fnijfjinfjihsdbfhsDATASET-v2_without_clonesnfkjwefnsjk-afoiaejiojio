//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *w1 = (WordFrequency *)a;
    WordFrequency *w2 = (WordFrequency *)b;
    return strcmp(w1->word, w2->word);
}

int main() {
    char line[1000];
    char word[MAX_WORD_LENGTH];
    char *token;
    FILE *file;
    WordFrequency *wordFrequencies = NULL;
    int numWords = 0;
    int i = 0;

    // Open file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read file line by line
    while (fgets(line, 1000, file)!= NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Convert line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line into words
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Check if word is already in array
            WordFrequency *existingWord = bsearch(token, wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
            if (existingWord!= NULL) {
                // Increment count of existing word
                existingWord->count++;
            } else {
                // Add new word to array
                if (numWords == MAX_WORDS) {
                    printf("Error: maximum number of words reached.\n");
                    exit(1);
                }
                strncpy(wordFrequencies[numWords].word, token, MAX_WORD_LENGTH);
                wordFrequencies[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Sort array by word frequency
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    // Print word frequency counts
    printf("Word Frequency:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }

    // Free memory
    free(wordFrequencies);

    return 0;
}