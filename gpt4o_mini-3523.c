//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char *word;
    int count;
} WordCount;

void initialize_word_count(WordCount *wc, const char *word) {
    wc->word = malloc(strlen(word) + 1);
    strcpy(wc->word, word);
    wc->count = 1;
}

void free_word_count(WordCount *wc) {
    free(wc->word);
}

int compare_words(const void *a, const void *b) {
    return strcmp(((WordCount *)a)->word, ((WordCount *)b)->word);
}

void process_line(char *line, WordCount *word_counts, int *word_count_index) {
    char *token = strtok(line, " \n");
    while (token != NULL) {
        // Convert the token to lowercase for uniformity
        for (int i = 0; token[i]; i++) {
            token[i] = tolower(token[i]);
        }

        // Check if the word is already in the word_counts array
        int found = 0;
        for (int i = 0; i < *word_count_index; i++) {
            if (strcmp(word_counts[i].word, token) == 0) {
                word_counts[i].count++;
                found = 1;
                break;
            }
        }

        // If the word was not found, add it to the list
        if (!found && *word_count_index < MAX_WORDS) {
            initialize_word_count(&word_counts[*word_count_index], token);
            (*word_count_index)++;
        }

        token = strtok(NULL, " \n");
    }
}

void print_word_counts(WordCount *word_counts, int word_count_index) {
    for (int i = 0; i < word_count_index; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

void cleanup_word_counts(WordCount *word_counts, int word_count_index) {
    for (int i = 0; i < word_count_index; i++) {
        free_word_count(&word_counts[i]);
    }
}

void sort_word_counts(WordCount *word_counts, int word_count_index) {
    qsort(word_counts, word_count_index, sizeof(WordCount), compare_words);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    WordCount word_counts[MAX_WORDS];
    int word_count_index = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        process_line(line, word_counts, &word_count_index);
    }

    fclose(file);

    // Sort the word counts alphabetically
    sort_word_counts(word_counts, word_count_index);

    // Print the results
    print_word_counts(word_counts, word_count_index);

    // Cleanup dynamically allocated memory
    cleanup_word_counts(word_counts, word_count_index);

    return EXIT_SUCCESS;
}