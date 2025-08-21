//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} word_count_pair;

int compare_word_count_pairs(const void *a, const void *b) {
    const word_count_pair *pa = (const word_count_pair *)a;
    const word_count_pair *pb = (const word_count_pair *)b;
    return strcmp(pa->word, pb->word);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char *line = NULL;
    size_t line_len = 0;
    ssize_t line_read;

    word_count_pair word_counts[MAX_WORDS];
    int num_words = 0;

    while ((line_read = getline(&line, &line_len, file)) != -1) {
        char *word = strtok(line, " ,.;:?!\n");
        while (word != NULL) {
            if (strlen(word) > MAX_WORD_LENGTH) {
                fprintf(stderr, "Error: word '%s' is too long\n", word);
                return EXIT_FAILURE;
            }

            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    fprintf(stderr, "Error: too many words\n");
                    return EXIT_FAILURE;
                }

                word_counts[num_words].word = malloc(strlen(word) + 1);
                if (word_counts[num_words].word == NULL) {
                    perror("Error allocating memory");
                    return EXIT_FAILURE;
                }
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }

            word = strtok(NULL, " ,.;:?!\n");
        }
    }

    free(line);
    fclose(file);

    qsort(word_counts, num_words, sizeof(word_count_pair), compare_word_count_pairs);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        free(word_counts[i].word);
    }

    return EXIT_SUCCESS;
}