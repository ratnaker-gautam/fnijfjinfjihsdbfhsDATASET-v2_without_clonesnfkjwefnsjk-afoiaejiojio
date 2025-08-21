//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define MAX_WORD_COUNT 10000

struct word {
    char *word;
    int count;
};

int main(void) {
    struct word *words = calloc(MAX_WORD_COUNT, sizeof(struct word));
    char line[1024];
    int i, j;

    // Read input from standard input
    while (fgets(line, 1024, stdin) != NULL) {
        // Tokenize the line into words
        char *token = strtok(line, " ");
        int word_count = 0;
        while (token != NULL) {
            // Check if the word is already in the word list
            for (i = 0; i < MAX_WORD_COUNT; i++) {
                if (words[i].word == token) {
                    words[i].count++;
                    break;
                }
            }
            // If the word is not in the list, add it
            if (i == MAX_WORD_COUNT) {
                words = realloc(words, (i + 1) * sizeof(struct word));
                words[i].word = token;
                words[i].count = 1;
            }
            token = strtok(NULL, " ");
        }
    }

    // Print the word count for each word
    for (i = 0; i < MAX_WORD_COUNT; i++) {
        if (words[i].count > 0) {
            printf("%d: %s\n", i, words[i].word);
        }
    }

    // Free memory
    free(words);

    return 0;
}