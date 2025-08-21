//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct word_freq {
    char *word;
    int count;
} word_freq;

int cmp_word_freq(const void *a, const void *b) {
    return strcmp(((word_freq *)a)->word, ((word_freq *)b)->word);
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

    char *line = NULL;
    size_t len = 0;
    ssize_t nread;
    int line_num = 0;
    word_freq *words = NULL;
    int num_words = 0;
    int max_words = 0;

    while ((nread = getline(&line, &len, fp)) != -1) {
        line_num++;
        char *word = strtok(line, " \t\n\r");
        while (word != NULL) {
            int found = 0;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (num_words >= max_words) {
                    max_words *= 2;
                    words = realloc(words, max_words * sizeof(*words));
                }
                words[num_words].word = strdup(word);
                words[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, " \t\n\r");
        }
    }

    free(line);
    fclose(fp);

    qsort(words, num_words, sizeof(*words), cmp_word_freq);

    printf("\nWord frequency:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s - %d\n", words[i].word, words[i].count);
    }

    for (int i = 0; i < num_words; i++) {
        free(words[i].word);
    }
    free(words);

    return EXIT_SUCCESS;
}