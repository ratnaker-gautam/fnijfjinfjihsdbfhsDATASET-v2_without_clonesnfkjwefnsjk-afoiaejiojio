//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} word_count_t;

int compare_words(const void *a, const void *b) {
    return strcmp(((word_count_t *)a)->word, ((word_count_t *)b)->word);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char buffer[BUFSIZ];
    char *word;
    word_count_t words[MAX_WORDS];
    int word_count = 0;

    while (fgets(buffer, BUFSIZ, fp) != NULL) {
        word = strtok(buffer, " .,;:\"");
        while (word != NULL) {
            int found = 0;
            for (int i = 0; i < word_count; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    found = 1;
                    words[i].count++;
                    break;
                }
            }
            if (!found) {
                strcpy(words[word_count].word, word);
                words[word_count].count = 1;
                word_count++;
            }
            word = strtok(NULL, " .,;:\"");
        }
    }

    fclose(fp);

    qsort(words, word_count, sizeof(word_count_t), compare_words);

    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return EXIT_SUCCESS;
}