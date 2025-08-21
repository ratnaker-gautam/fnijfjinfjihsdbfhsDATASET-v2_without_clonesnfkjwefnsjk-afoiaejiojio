//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct word {
    char *str;
    int count;
};

int compare_words(const void *a, const void *b) {
    return strcmp(((struct word *)a)->str, ((struct word *)b)->str);
}

int main() {
    // Initialize the word list
    struct word *words = NULL;
    int num_words = 0;

    // Read the input file
    char *input = NULL;
    size_t input_size = 0;
    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening input file\n");
        return 1;
    }
    getline(&input, &input_size, fp);
    fclose(fp);

    // Tokenize the input
    char *token = strtok(input, " ");
    while (token != NULL) {
        // Check if the word is already in the list
        int found = 0;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].str) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        // If the word is not in the list, add it
        if (!found) {
            words = realloc(words, (num_words + 1) * sizeof(struct word));
            words[num_words].str = strdup(token);
            words[num_words].count = 1;
            num_words++;
        }

        // Get the next token
        token = strtok(NULL, " ");
    }

    // Sort the word list
    qsort(words, num_words, sizeof(struct word), compare_words);

    // Print the word list
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].str, words[i].count);
    }

    // Free the memory
    for (int i = 0; i < num_words; i++) {
        free(words[i].str);
    }
    free(words);
    free(input);

    return 0;
}