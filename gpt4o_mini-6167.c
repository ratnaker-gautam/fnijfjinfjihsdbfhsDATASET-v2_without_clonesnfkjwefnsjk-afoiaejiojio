//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER 1024
#define INITIAL_WORD_COUNT 100

typedef struct {
    char **words;
    int *counts;
    int size;
    int capacity;
} WordFrequency;

void initialize_word_frequency(WordFrequency *wf) {
    wf->size = 0;
    wf->capacity = INITIAL_WORD_COUNT;
    wf->words = malloc(wf->capacity * sizeof(char *));
    wf->counts = malloc(wf->capacity * sizeof(int));
}

void free_word_frequency(WordFrequency *wf) {
    for (int i = 0; i < wf->size; ++i) {
        free(wf->words[i]);
    }
    free(wf->words);
    free(wf->counts);
}

void add_word(WordFrequency *wf, const char *word) {
    // Check if we need to resize
    if (wf->size >= wf->capacity) {
        wf->capacity *= 2;
        wf->words = realloc(wf->words, wf->capacity * sizeof(char *));
        wf->counts = realloc(wf->counts, wf->capacity * sizeof(int));
    }
    
    for (int i = 0; i < wf->size; ++i) {
        if (strcmp(wf->words[i], word) == 0) {
            wf->counts[i]++;
            return;
        }
    }

    wf->words[wf->size] = strdup(word);
    wf->counts[wf->size] = 1;
    wf->size++;
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void count_words(FILE *file, WordFrequency *wf) {
    char buffer[MAX_BUFFER];

    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, " \t\n");
        while (token) {
            to_lowercase(token);
            add_word(wf, token);
            token = strtok(NULL, " \t\n");
        }
    }
}

void print_word_frequency(const WordFrequency *wf) {
    printf("Word Frequency:\n");
    for (int i = 0; i < wf->size; ++i) {
        printf("%s: %d\n", wf->words[i], wf->counts[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    WordFrequency wf;
    initialize_word_frequency(&wf);

    count_words(file, &wf);
    fclose(file);

    print_word_frequency(&wf);
    free_word_frequency(&wf);

    return EXIT_SUCCESS;
}