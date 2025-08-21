//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 20
#define MAX_LINES 100

struct word {
    char *word;
    int count;
};

int main() {
    char line[MAX_LINES];
    struct word *words = NULL;
    int i, j, word_count = 0;

    // Initialize the word array
    for (i = 0; i < MAX_LINES; i++) {
        line[i] = '\0';
    }

    // Read the input file
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        perror("Error opening input file");
        return 1;
    }

    // Read each line from the file
    while (fgets(line, MAX_LINES, file) != NULL) {
        // Tokenize the line into words
        char *token = strtok(line, " ");
        while (token != NULL && word_count < MAX_WORD_LENGTH) {
            words = realloc(words, (word_count + 1) * sizeof(struct word));
            if (words == NULL) {
                perror("Error allocating memory");
                return 1;
            }
            words[word_count].word = token;
            words[word_count].count = 1;
            token = strtok(NULL, " ");
            word_count++;
        }
    }

    // Print the word count for each word
    for (i = 0; i < word_count; i++) {
        printf("%d: %s\n", words[i].count, words[i].word);
    }

    // Free the memory allocated for the word array
    free(words);

    return 0;
}