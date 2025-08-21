//Falcon-180B DATASET v1.0 Category: Text processing ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

void print_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int compare_word_counts(const void *a, const void *b) {
    WordCount *word_count_a = (WordCount *)a;
    WordCount *word_count_b = (WordCount *)b;

    if (word_count_a->count > word_count_b->count) {
        return -1;
    } else if (word_count_a->count < word_count_b->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int num_words = 0;
    WordCount word_counts[MAX_NUM_WORDS];

    printf("Enter text:\n");
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        int word_index = 0;
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (num_words >= MAX_NUM_WORDS) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }
            strcpy(word_counts[num_words].word, token);
            word_counts[num_words].count = 1;
            num_words++;

            if (num_words == MAX_NUM_WORDS) {
                break;
            }

            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    qsort(word_counts, num_words, sizeof(WordCount), compare_word_counts);

    printf("Word counts:\n");
    print_word_counts(word_counts, num_words);

    return 0;
}