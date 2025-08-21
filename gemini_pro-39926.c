//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct word_count {
    char *word;
    int count;
};

int compare_word_counts(const void *a, const void *b) {
    const struct word_count *wa = (const struct word_count *)a;
    const struct word_count *wb = (const struct word_count *)b;
    return strcmp(wa->word, wb->word);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char *buffer = NULL;
    size_t buffer_size = 0;
    ssize_t read_size = 0;

    while ((read_size = getline(&buffer, &buffer_size, fp)) != -1) {
        char *word = strtok(buffer, " ");
        while (word != NULL) {
            // remove punctuation
            for (char *c = word; *c != '\0'; c++) {
                if (ispunct(*c)) {
                    *c = '\0';
                    break;
                }
            }
            if (*word != '\0') {
                // convert to lowercase
                for (char *c = word; *c != '\0'; c++) {
                    *c = tolower(*c);
                }
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(fp);

    struct word_count *word_counts = NULL;
    size_t word_count_size = 0;
    size_t word_count_capacity = 0;

    for (char *word = strtok(buffer, " "); word != NULL; word = strtok(NULL, " ")) {
        if (*word != '\0') {
            size_t i = 0;
            for (; i < word_count_size; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == word_count_size) {
                if (word_count_size == word_count_capacity) {
                    word_count_capacity += 1024;
                    word_counts = realloc(word_counts, word_count_capacity * sizeof(struct word_count));
                }
                word_counts[word_count_size].word = strdup(word);
                word_counts[word_count_size].count = 1;
                word_count_size++;
            }
        }
    }

    qsort(word_counts, word_count_size, sizeof(struct word_count), compare_word_counts);

    for (size_t i = 0; i < word_count_size; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        free(word_counts[i].word);
    }
    free(word_counts);
    free(buffer);

    return EXIT_SUCCESS;
}