//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordCount;

int main() {
    // Allocate memory for the array of word counts.
    WordCount *wordCounts = malloc(sizeof(WordCount) * MAX_WORDS);
    if (wordCounts == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for word counts.\n");
        return EXIT_FAILURE;
    }

    // Initialize the array of word counts.
    for (int i = 0; i < MAX_WORDS; i++) {
        wordCounts[i].word = NULL;
        wordCounts[i].count = 0;
    }

    // Read the input text.
    char input[1024];
    while (fgets(input, sizeof(input), stdin)) {
        // Tokenize the input text into words.
        char *token = strtok(input, " ");
        while (token != NULL) {
            // Convert the word to lowercase.
            for (int i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }

            // Find the word in the array of word counts.
            int index = -1;
            for (int i = 0; i < MAX_WORDS; i++) {
                if (wordCounts[i].word != NULL && strcmp(wordCounts[i].word, token) == 0) {
                    index = i;
                    break;
                }
            }

            // If the word was not found, add it to the array of word counts.
            if (index == -1) {
                index = 0;
                while (wordCounts[index].word != NULL) {
                    index++;
                }
                wordCounts[index].word = strdup(token);
                wordCounts[index].count = 0;
            }

            // Increment the count of the word.
            wordCounts[index].count++;

            // Get the next token.
            token = strtok(NULL, " ");
        }
    }

    // Print the array of word counts.
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].word != NULL) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }

    // Free the memory allocated for the array of word counts.
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].word != NULL) {
            free(wordCounts[i].word);
        }
    }
    free(wordCounts);

    return EXIT_SUCCESS;
}