//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MIN_WORD_LENGTH 3

struct word {
    char *text;
    size_t length;
};

struct stats {
    size_t word_count;
    size_t char_count;
    size_t avg_word_length;
    size_t max_word_length;
    size_t min_word_length;
};

void init_stats(struct stats *stats) {
    stats->word_count = 0;
    stats->char_count = 0;
    stats->avg_word_length = 0;
    stats->max_word_length = 0;
    stats->min_word_length = 0;
}

void add_word(struct stats *stats, char *word) {
    size_t length = strlen(word);
    if (length >= MIN_WORD_LENGTH && length <= MAX_LENGTH) {
        stats->word_count++;
        stats->char_count += length;
        if (length > stats->max_word_length) {
            stats->max_word_length = length;
        }
        if (length < stats->min_word_length) {
            stats->min_word_length = length;
        }
    }
}

void print_stats(struct stats *stats) {
    printf("Word Count: %zu\n", stats->word_count);
    printf("Char Count: %zu\n", stats->char_count);
    printf("Avg Word Length: %zu\n", stats->avg_word_length);
    printf("Max Word Length: %zu\n", stats->max_word_length);
    printf("Min Word Length: %zu\n", stats->min_word_length);
}

int main() {
    struct stats stats;
    init_stats(&stats);

    char text[] = "The quick brown fox jumps over the lazy dog";
    char *words[] = { "The", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog" };
    size_t i;

    for (i = 0; i < sizeof(words) / sizeof(words[0]); i++) {
        add_word(&stats, words[i]);
    }

    print_stats(&stats);

    return 0;
}