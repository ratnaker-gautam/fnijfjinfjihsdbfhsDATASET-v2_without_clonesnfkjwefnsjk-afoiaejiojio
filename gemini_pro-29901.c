//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *str;
    int len;
} word_t;

int main() {
    FILE *fp;
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    while ((read = getline(&line, &len, fp)) != -1) {
        word_t **words = NULL;
        int word_count = 0;
        int capacity = 0;

        // Tokenize the line into words
        char *token = strtok(line, " .,;:?!");
        while (token) {
            // Reallocate the words array if necessary
            if (word_count >= capacity) {
                capacity += 16;
                words = realloc(words, sizeof(*words) * capacity);
            }

            // Copy the token into the words array
            words[word_count] = malloc(sizeof(**words));
            words[word_count]->str = strdup(token);
            words[word_count]->len = strlen(words[word_count]->str);
            word_count++;

            // Get the next token
            token = strtok(NULL, " .,;:?!");
        }

        // Print the word count
        printf("Word count: %d\n", word_count);

        // Free the words array
        for (int i = 0; i < word_count; i++) {
            free(words[i]->str);
            free(words[i]);
        }
        free(words);
    }

    fclose(fp);
    free(line);

    return EXIT_SUCCESS;
}