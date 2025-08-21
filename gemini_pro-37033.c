//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_LEN 100

typedef struct {
    char *word;
    int count;
} word_t;

int main() {
    // Initialize the array of words
    word_t words[MAX_WORDS];
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word = NULL;
        words[i].count = 0;
    }

    // Read the input file
    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    // Read each line of the file
    char line[MAX_LEN];
    while (fgets(line, MAX_LEN, fp) != NULL) {
        // Tokenize the line into words
        char *token = strtok(line, " ");
        while (token != NULL) {
            // Check if the word is already in the array
            int found = 0;
            for (int i = 0; i < MAX_WORDS; i++) {
                if (words[i].word != NULL && strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // If the word is not in the array, add it
            if (!found) {
                for (int i = 0; i < MAX_WORDS; i++) {
                    if (words[i].word == NULL) {
                        words[i].word = strdup(token);
                        words[i].count = 1;
                        break;
                    }
                }
            }

            // Get the next token
            token = strtok(NULL, " ");
        }
    }

    // Close the input file
    fclose(fp);

    // Print the word frequencies
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word != NULL) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    // Free the memory allocated for the words
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word != NULL) {
            free(words[i].word);
        }
    }

    return EXIT_SUCCESS;
}