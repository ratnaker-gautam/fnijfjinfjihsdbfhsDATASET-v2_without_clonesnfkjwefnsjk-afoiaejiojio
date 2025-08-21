//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WORD_LEN 256
#define MAX_SPAM_THRESHOLD 5

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int compare_word_count(const void *a, const void *b) {
    const struct word_count *word_a = a;
    const struct word_count *word_b = b;

    if (word_a->count < word_b->count) {
        return -1;
    } else if (word_a->count > word_b->count) {
        return 1;
    } else {
        return 0;
    }
}

int main(void) {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    struct word_count *word_counts = NULL;
    int num_word_counts = 0;

    while ((read = getline(&line, &len, stdin)) != -1) {
        char *word = strtok(line, " ");

        while (word != NULL) {
            int i;
            for (i = 0; i < num_word_counts; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            if (i == num_word_counts) {
                struct word_count new_word_count;
                strcpy(new_word_count.word, word);
                new_word_count.count = 1;
                word_counts = realloc(word_counts, (num_word_counts + 1) * sizeof(struct word_count));
                word_counts[num_word_counts++] = new_word_count;
            }

            word = strtok(NULL, " ");
        }
    }

    qsort(word_counts, num_word_counts, sizeof(struct word_count), compare_word_count);

    for (int i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    free(line);
    free(word_counts);

    return 0;
}