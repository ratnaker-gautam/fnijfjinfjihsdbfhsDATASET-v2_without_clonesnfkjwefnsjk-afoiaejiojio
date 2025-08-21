//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define WORD_DELIMITERS " \t\n.,!?;:\"()[]{}<>"

typedef struct WordCount {
    char *word;
    int count;
} WordCount;

void initialize_word_count(WordCount *wc, const char *word) {
    wc->word = strdup(word);
    wc->count = 1;
}

void free_word_count(WordCount *wc) {
    free(wc->word);
}

int word_exists(WordCount *word_counts, int total_words, const char *word) {
    for (int i = 0; i < total_words; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void add_word(WordCount *word_counts, const char *word, int *total_words) {
    int index = word_exists(word_counts, *total_words, word);
    if (index != -1) {
        word_counts[index].count++;
    } else {
        if (*total_words >= MAX_LINE_LENGTH) {
            fprintf(stderr, "Exceeded maximum word count storage.\n");
            return;
        }
        initialize_word_count(&word_counts[*total_words], word);
        (*total_words)++;
    }
}

void print_word_counts(WordCount *word_counts, int total_words) {
    printf("Word Counts:\n");
    for (int i = 0; i < total_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

void free_word_counts(WordCount *word_counts, int total_words) {
    for (int i = 0; i < total_words; i++) {
        free_word_count(&word_counts[i]);
    }
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    WordCount word_counts[MAX_LINE_LENGTH] = {0};
    char line[MAX_LINE_LENGTH];
    int total_words = 0;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, WORD_DELIMITERS);
        while (token) {
            // Convert token to lowercase for case-insensitive counting
            for (char *p = token; *p; ++p) {
                *p = tolower(*p);
            }
            add_word(word_counts, token, &total_words);
            token = strtok(NULL, WORD_DELIMITERS);
        }
    }

    fclose(file);
    print_word_counts(word_counts, total_words);
    free_word_counts(word_counts, total_words);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    process_file(argv[1]);

    return EXIT_SUCCESS;
}