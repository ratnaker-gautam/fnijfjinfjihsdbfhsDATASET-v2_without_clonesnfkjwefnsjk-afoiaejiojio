//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int word_compare(const void *a, const void *b) {
    return ((WordFrequency *)b)->count - ((WordFrequency *)a)->count;
}

void add_word(WordFrequency *words, int *word_count, const char *word) {
    for (int i = 0; i < *word_count; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    strncpy(words[*word_count].word, word, MAX_WORD_LEN);
    words[*word_count].count = 1;
    (*word_count)++;
}

void summarize_text(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    WordFrequency words[MAX_WORDS];
    int word_count = 0;

    char buffer[MAX_WORD_LEN];
    while (fscanf(file, "%99s", buffer) == 1) {
        to_lower_case(buffer);
        add_word(words, &word_count, buffer);
    }
    fclose(file);

    qsort(words, word_count, sizeof(WordFrequency), word_compare);

    printf("Word Frequency Summary:\n");
    for (int i = 0; i < word_count && i < 10; i++) {  // Display top 10 words
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    summarize_text(argv[1]);
    return EXIT_SUCCESS;
}