//Falcon-180B DATASET v1.0 Category: Data mining ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int compare_word_counts(const void *a, const void *b) {
    const struct word_count *wc1 = a;
    const struct word_count *wc2 = b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *fp;
    char line[100];
    char *word;
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;

    srand(time(NULL));

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                break;
            }

            int len = strlen(word);
            if (len > MAX_WORD_LEN) {
                len = MAX_WORD_LEN;
            }

            strncpy(word_counts[num_words].word, word, len);
            word_counts[num_words].word[len] = '\0';
            word_counts[num_words].count = 1;

            num_words++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    qsort(word_counts, num_words, sizeof(struct word_count), compare_word_counts);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}