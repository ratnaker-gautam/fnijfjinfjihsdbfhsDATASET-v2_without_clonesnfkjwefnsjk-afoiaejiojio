//LLAMA2-13B DATASET v1.0 Category: Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MAX_ARRAY_SIZE 100

void generateRandomWords(char** words, int* wordCount) {
    int i, j, k;
    char word[MAX_WORD_LENGTH];

    // Initialize word count and words array
    *wordCount = 0;
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        words[i] = malloc(MAX_WORD_LENGTH * sizeof(char));
        memset(words[i], 0, MAX_WORD_LENGTH);
    }

    // Generate random words
    for (i = 0; i < 10; i++) {
        // Generate a random word length
        j = rand() % (MAX_WORD_LENGTH - 1) + 1;

        // Generate a random word
        for (k = 0; k < j; k++) {
            word[k] = 'a' + (rand() % 26);
        }
        word[j] = '\0';

        // Add word to words array
        strcpy(words[*wordCount], word);
        (*wordCount)++;
    }
}

int main() {
    char** words;
    int wordCount;

    // Generate random words
    generateRandomWords(&words, &wordCount);

    // Print the generated words
    for (int i = 0; i < wordCount; i++) {
        printf("%s\n", words[i]);
    }

    // Free memory
    for (int i = 0; i < wordCount; i++) {
        free(words[i]);
    }
    free(words);

    return 0;
}