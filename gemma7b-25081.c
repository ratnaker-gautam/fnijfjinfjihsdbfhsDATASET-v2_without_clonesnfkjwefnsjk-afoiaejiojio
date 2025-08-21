//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct Word {
    char *word;
    int frequency;
} Word;

void word_frequency(char *text) {
    Word words[MAX_WORDS];
    int i = 0, word_count = 0, found = 0;

    // Allocate memory for words
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].word = NULL;
        words[i].frequency = 0;
    }

    // Tokenize the text
    char *token = strtok(text, " ");

    // Iterate over tokens
    while (token) {
        found = 0;
        // Compare each token to existing words
        for (i = 0; i < word_count; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].frequency++;
                found = 1;
            }
        }

        // If the token is new, add it to the list
        if (!found) {
            words[word_count].word = strdup(token);
            words[word_count].frequency = 1;
            word_count++;
        }

        token = strtok(NULL, " ");
    }

    // Print the word frequencies
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    word_frequency("The quick brown fox jumps over the lazy dog.");
    word_frequency("This is a sample text.");

    return 0;
}