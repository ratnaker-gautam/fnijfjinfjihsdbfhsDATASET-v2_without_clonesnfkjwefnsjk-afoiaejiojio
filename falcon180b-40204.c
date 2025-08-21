//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 32
#define MAX_WORDS 1000

struct word_t {
    char word[MAX_WORD_LEN + 1];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_t *word_a = (struct word_t *) a;
    struct word_t *word_b = (struct word_t *) b;

    return strcmp(word_a->word, word_b->word);
}

void count_words(char *line, struct word_t *words) {
    char *word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            strcpy(words[i].word, word);
            words[i].count = 1;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(struct word_t *words, int num_words) {
    qsort(words, num_words, sizeof(struct word_t), compare_words);

    printf("Word Counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *fp;
    char line[1024];
    struct word_t words[MAX_WORDS];
    int num_words = 0;

    fp = fopen("logfile.txt", "r");
    if (fp == NULL) {
        printf("Error opening logfile.txt\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        count_words(line, words);
        num_words++;
    }

    fclose(fp);

    print_word_counts(words, num_words);

    return 0;
}