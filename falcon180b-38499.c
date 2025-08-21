//Falcon-180B DATASET v1.0 Category: Text processing ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH + 1];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_count *word_a = a;
    const struct word_count *word_b = b;

    return strcmp(word_a->word, word_b->word);
}

void print_word_counts(struct word_count *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", argv[1]);
        return 1;
    }

    struct word_count word_counts[1000];
    int num_words = 0;

    char word[MAX_WORD_LENGTH + 1];
    char ch;

    while ((ch = fgetc(fp))!= EOF) {
        if (isspace(ch)) {
            if (num_words >= 1000) {
                fprintf(stderr, "Error: too many words in file\n");
                fclose(fp);
                return 1;
            }

            word[strcspn(word, "\n")] = '\0'; // Remove newline character if present

            struct word_count *found_word = NULL;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    found_word = &word_counts[i];
                    break;
                }
            }

            if (found_word == NULL) {
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }
        } else {
            strncat(word, &ch, 1);
        }
    }

    fclose(fp);

    print_word_counts(word_counts, num_words);

    return 0;
}