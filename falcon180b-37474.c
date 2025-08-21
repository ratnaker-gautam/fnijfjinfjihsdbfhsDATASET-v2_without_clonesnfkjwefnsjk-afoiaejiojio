//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define WORD_LEN 64

struct word_count {
    char word[WORD_LEN];
    int count;
};

bool compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b) < 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        exit(1);
    }

    char line[256];
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, " \t\n\r");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                fprintf(stderr, "Maximum number of words reached.\n");
                exit(1);
            }

            int len = strlen(word);
            if (len > WORD_LEN) {
                fprintf(stderr, "Word length exceeds limit: %s\n", word);
                exit(1);
            }

            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;

            word = strtok(NULL, " \t\n\r");
        }
    }

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}