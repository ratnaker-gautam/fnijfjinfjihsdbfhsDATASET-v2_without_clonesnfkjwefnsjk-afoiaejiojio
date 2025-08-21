//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 255

typedef struct {
    char *word;
    int count;
} word_count_pair;

int compare_word_count_pairs(const void *a, const void *b) {
    const word_count_pair *wc1 = (const word_count_pair *)a;
    const word_count_pair *wc2 = (const word_count_pair *)b;

    return wc2->count - wc1->count;
}

int main() {
    FILE *fp;
    char *filename = "input.txt";

    fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return EXIT_FAILURE;
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    word_count_pair word_counts[MAX_WORDS];
    int num_words = 0;

    while ((read = getline(&line, &len, fp)) != -1) {
        char *word = strtok(line, " ");
        while (word != NULL) {
            int found = 0;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                if (num_words >= MAX_WORDS) {
                    fprintf(stderr, "Error: Too many words in file\n");
                    return EXIT_FAILURE;
                }

                word_counts[num_words].word = strdup(word);
                word_counts[num_words].count = 1;
                num_words++;
            }

            word = strtok(NULL, " ");
        }
    }

    fclose(fp);

    qsort(word_counts, num_words, sizeof(word_count_pair), compare_word_count_pairs);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    for (int i = 0; i < num_words; i++) {
        free(word_counts[i].word);
    }

    free(line);

    return EXIT_SUCCESS;
}