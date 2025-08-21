//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define INITIAL_SIZE 10

typedef struct {
    char *word;
    int count;
} WordFrequency;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int compare(const void *a, const void *b) {
    WordFrequency *wordFreqA = (WordFrequency *)a;
    WordFrequency *wordFreqB = (WordFrequency *)b;
    return wordFreqB->count - wordFreqA->count; // Sort in descending order
}

int main() {
    char input[1000];
    WordFrequency *wordList = malloc(INITIAL_SIZE * sizeof(WordFrequency));
    int capacity = INITIAL_SIZE;
    int size = 0;

    if (!wordList) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    printf("Please enter text (ending with an empty line):\n");

    // Read multiple lines until an empty line is encountered
    while (1) {
        fgets(input, sizeof(input), stdin);
        if (strcmp(input, "\n") == 0) break; // Exit on empty line

        char *token = strtok(input, " \n\t");
        while (token != NULL) {
            to_lowercase(token);

            // Check if the word already exists
            int found = 0;
            for (int i = 0; i < size; i++) {
                if (strcmp(wordList[i].word, token) == 0) {
                    wordList[i].count++;
                    found = 1;
                    break;
                }
            }

            // If the word is not found, add it
            if (!found) {
                if (size >= capacity) {
                    capacity *= 2; // Double the capacity
                    wordList = realloc(wordList, capacity * sizeof(WordFrequency));
                    if (!wordList) {
                        fprintf(stderr, "Memory allocation failed.\n");
                        return 1;
                    }
                }

                wordList[size].word = malloc((strlen(token) + 1) * sizeof(char));
                if (!wordList[size].word) {
                    fprintf(stderr, "Memory allocation failed.\n");
                    return 1;
                }
                strcpy(wordList[size].word, token);
                wordList[size].count = 1;
                size++;
            }

            token = strtok(NULL, " \n\t");
        }
    }

    // Sort the word frequencies
    qsort(wordList, size, sizeof(WordFrequency), compare);

    // Print the results
    printf("\nWord Frequency Count:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
        free(wordList[i].word); // Free the word after use
    }

    free(wordList); // Free the word list
    return 0;
}