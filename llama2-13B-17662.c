//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define WORD_COUNT_MAX 100000

struct word {
    char *word;
    int count;
};

struct node {
    struct word word;
    struct node *next;
};

int main() {
    struct node *head = NULL, *current = NULL;
    char line[1024];
    char *token;
    int i, word_count = 0;

    // Initialize the word count array
    struct word *words = calloc(WORD_COUNT_MAX, sizeof(struct word));

    // Read input from standard input
    while (fgets(line, 1024, stdin) != NULL) {
        token = strtok(line, " ");
        while (token != NULL && word_count < WORD_COUNT_MAX) {
            // Check if the word is already in the count array
            for (i = 0; i < word_count; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    // Increment the count of the existing word
                    words[i].count++;
                    break;
                }
            }

            // If the word is not in the count array, add it
            if (i == word_count) {
                words[word_count].word = token;
                words[word_count].count = 1;
                word_count++;
            }

            token = strtok(NULL, " ");
        }
    }

    // Print the word count
    for (i = 0; i < word_count; i++) {
        printf("%d. %s\n", i + 1, words[i].word);
    }

    // Free memory
    free(words);

    return 0;
}