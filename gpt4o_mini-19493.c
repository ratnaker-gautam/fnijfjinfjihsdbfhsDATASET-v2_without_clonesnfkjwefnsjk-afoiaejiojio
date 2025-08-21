//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 1024
#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

void initialize_word_count(WordCount *wc, const char *word) {
    wc->word = strdup(word);
    wc->count = 1;
}

int find_word(WordCount *wc_array, int count, const char *word) {
    for (int i = 0; i < count; i++) {
        if (strcmp(wc_array[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void add_word(WordCount *wc_array, int *count, const char *word) {
    int index = find_word(wc_array, *count, word);
    if (index != -1) {
        wc_array[index].count++;
    } else {
        if (*count < MAX_WORDS) {
            initialize_word_count(&wc_array[*count], word);
            (*count)++;
        } else {
            fprintf(stderr, "Error: Maximum word limit reached. Cannot add more words.\n");
        }
    }
}

void free_word_counts(WordCount *wc_array, int count) {
    for (int i = 0; i < count; i++) {
        free(wc_array[i].word);
    }
}

void print_word_counts(WordCount *wc_array, int count) {
    printf("Word Counts:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", wc_array[i].word, wc_array[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_STRING_LENGTH];
    const char *filename = "input.txt";
    WordCount word_counts[MAX_WORDS];
    int word_count = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n\t.,!?:;");
        while (token != NULL) {
            add_word(word_counts, &word_count, token);
            token = strtok(NULL, " \n\t.,!?:;");
        }
    }

    fclose(file);
    print_word_counts(word_counts, word_count);
    free_word_counts(word_counts, word_count);

    return EXIT_SUCCESS;
}