//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

typedef struct {
    char *word;
    int count;
} WordFrequency;

int main() {
    // Create an array to store the words and their frequencies.
    WordFrequency words[MAX_WORDS];

    // Initialize the array.
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word = NULL;
        words[i].count = 0;
    }

    // Read the input text.
    char *text = malloc(100000);
    scanf("%s", text);

    // Tokenize the input text.
    char *token = strtok(text, " ");
    while (token != NULL) {
        // Convert the token to lowercase.
        for (int i = 0; token[i] != '\0'; i++) {
            token[i] = tolower(token[i]);
        }

        // Check if the word is already in the array.
        int found = 0;
        for (int i = 0; i < MAX_WORDS; i++) {
            if (words[i].word != NULL && strcmp(words[i].word, token) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        // If the word is not in the array, add it.
        if (!found) {
            for (int i = 0; i < MAX_WORDS; i++) {
                if (words[i].word == NULL) {
                    words[i].word = malloc(MAX_WORD_LEN);
                    strcpy(words[i].word, token);
                    words[i].count = 1;
                    break;
                }
            }
        }

        // Get the next token.
        token = strtok(NULL, " ");
    }

    // Print the word frequencies.
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word != NULL) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    // Free the allocated memory.
    free(text);
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word != NULL) {
            free(words[i].word);
        }
    }

    return 0;
}