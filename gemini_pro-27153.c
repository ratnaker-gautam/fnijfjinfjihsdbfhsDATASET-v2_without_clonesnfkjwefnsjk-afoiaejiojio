//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000

typedef struct {
    char *word;
    int count;
} word_count;

int compare_word_counts(const void *a, const void *b) {
    const word_count *wc1 = a;
    const word_count *wc2 = b;

    return wc2->count - wc1->count;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    char *text = NULL;
    size_t text_size = 0;
    getline(&text, &text_size, fp);

    fclose(fp);

    char *token = strtok(text, " ,.-;:\n\r\t");
    word_count word_counts[MAX_WORDS];
    int num_words = 0;

    while (token != NULL) {
        char *lower_token = strdup(token);
        for (char *p = lower_token; *p != '\0'; p++) {
            *p = tolower(*p);
        }

        int found = 0;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(lower_token, word_counts[i].word) == 0) {
                word_counts[i].count++;
                found = 1;
                break;
            }
        }

        if (!found) {
            word_counts[num_words].word = lower_token;
            word_counts[num_words].count = 1;
            num_words++;
        }

        token = strtok(NULL, " ,.-;:\n\r\t");
    }

    qsort(word_counts, num_words, sizeof(word_count), compare_word_counts);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    for (int i = 0; i < num_words; i++) {
        free(word_counts[i].word);
    }

    free(text);

    return 0;
}