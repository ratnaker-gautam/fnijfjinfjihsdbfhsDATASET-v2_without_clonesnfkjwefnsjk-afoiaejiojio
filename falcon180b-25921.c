//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word_a = (struct word_count *)a;
    struct word_count *word_b = (struct word_count *)b;

    return strcmp(word_a->word, word_b->word);
}

void print_word_counts(struct word_count *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int in_word = 0;
    struct word_count word_counts[1000];
    int num_words = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int line_len = strlen(line);
        int word_len = 0;

        for (int i = 0; i < line_len; i++) {
            if (isspace(line[i])) {
                if (word_len > 0) {
                    in_word = 0;
                    strncpy(word_counts[num_words].word, word, MAX_WORD_LENGTH - 1);
                    word_counts[num_words].word[MAX_WORD_LENGTH - 1] = '\0';
                    word_counts[num_words].count++;
                    num_words++;
                }
            } else {
                if (!in_word) {
                    in_word = 1;
                    strncpy(word, &line[i], MAX_WORD_LENGTH - 1);
                    word[MAX_WORD_LENGTH - 1] = '\0';
                    word_len = strlen(word);
                }
            }
        }

        if (in_word && word_len > 0) {
            strncpy(word_counts[num_words].word, word, MAX_WORD_LENGTH - 1);
            word_counts[num_words].word[MAX_WORD_LENGTH - 1] = '\0';
            word_counts[num_words].count++;
            num_words++;
        }
    }

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}