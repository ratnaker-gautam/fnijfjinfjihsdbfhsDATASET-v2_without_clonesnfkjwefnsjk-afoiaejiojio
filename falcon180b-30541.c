//Falcon-180B DATASET v1.0 Category: Database querying ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_word_counts(const void *a, const void *b) {
    const WordCount *wc_a = (const WordCount *)a;
    const WordCount *wc_b = (const WordCount *)b;

    if (wc_a->count > wc_b->count) {
        return -1;
    } else if (wc_a->count < wc_b->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *input_file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        char *token = strtok(line, ",.!?;:");

        while (token!= NULL) {
            int i;

            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, token) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                strncpy(word_counts[num_words].word, token, MAX_WORD_LENGTH);
                word_counts[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.!?;:");
        }
    }

    qsort(word_counts, num_words, sizeof(WordCount), compare_word_counts);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    fclose(input_file);

    return 0;
}