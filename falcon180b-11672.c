//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000000

struct word_count {
    char *word;
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word_a = (struct word_count *)a;
    struct word_count *word_b = (struct word_count *)b;

    return strcmp(word_a->word, word_b->word);
}

void count_words(FILE *file, struct word_count *word_counts, int num_words) {
    char word[100];
    char *token;
    int i;

    rewind(file);

    while (fscanf(file, "%99s", word)!= EOF) {
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }

        token = strtok(word, ",.?!;:");

        while (token!= NULL) {
            int j;
            for (j = 0; j < num_words; j++) {
                if (strcmp(token, word_counts[j].word) == 0) {
                    word_counts[j].count++;
                    break;
                }
            }

            if (j == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: Maximum number of words (%d) reached.\n", MAX_WORDS);
                    exit(1);
                }

                word_counts[num_words].word = strdup(token);
                word_counts[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);
}

void print_word_counts(struct word_count *word_counts, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    count_words(file, word_counts, num_words);
    print_word_counts(word_counts, num_words);

    fclose(file);

    return 0;
}