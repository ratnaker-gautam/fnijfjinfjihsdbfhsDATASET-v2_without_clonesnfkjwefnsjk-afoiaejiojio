//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WORD_COUNT_HASH_SIZE 1009

struct word_count {
    char *word;
    int count;
};

struct word_count_hash {
    int size;
    struct word_count **table;
};

void init_word_count_hash(struct word_count_hash *hash) {
    hash->size = WORD_COUNT_HASH_SIZE;
    hash->table = calloc(hash->size, sizeof(struct word_count *));
}

void add_word_to_hash(struct word_count_hash *hash, char *word) {
    int i = hash->size - 1;
    struct word_count *new_word = calloc(1, sizeof(struct word_count));
    new_word->word = word;
    new_word->count = 1;

    while (i >= 0 && strcmp(hash->table[i]->word, word) > 0) {
        i--;
    }

    if (i < 0) {
        hash->table[i + 1] = new_word;
    } else {
        hash->table[i]->count++;
    }
}

void print_word_cloud(struct word_count_hash *hash) {
    int i, j;
    char word[100];
    int size = 10;

    for (i = 0; i < hash->size; i++) {
        struct word_count *word_count = hash->table[i];

        for (j = 0; j < size; j++) {
            if (word_count->count > 0) {
                sprintf(word, "%c%s", word_count->count >= size ? '*' : ' ', word_count->word);
                printf("%s\n", word);
            }
        }
    }
}

void print_frequency_distribution(struct word_count_hash *hash) {
    int i, j;
    char word[100];
    int size = 10;

    for (i = 0; i < hash->size; i++) {
        struct word_count *word_count = hash->table[i];

        for (j = 0; j < size; j++) {
            if (word_count->count > 0) {
                sprintf(word, "%d%s", word_count->count, word_count->word);
                printf("%s\n", word);
            }
        }
    }
}

int main() {
    struct word_count_hash hash;
    char input_text[] = "This is a sample text for word count analysis.";
    char word[100];
    int i, j;

    init_word_count_hash(&hash);

    for (i = 0; i < strlen(input_text); i++) {
        char c = input_text[i];

        if (isalpha(c)) {
            add_word_to_hash(&hash, word);
            word[0] = c;
            word[1] = '\0';
        }
    }

    print_word_cloud(&hash);
    print_frequency_distribution(&hash);

    return 0;
}