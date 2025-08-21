//Falcon-180B DATASET v1.0 Category: Data mining ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

void merge_word_counts(struct word_count *dest, struct word_count *src) {
    strcpy(dest->word, src->word);
    dest->count += src->count;
}

void merge_sort_word_counts(struct word_count *word_counts, int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = (left + right) / 2;
    merge_sort_word_counts(word_counts, left, mid);
    merge_sort_word_counts(word_counts, mid + 1, right);
    merge_word_counts(word_counts + left, word_counts + mid + 1);
}

void print_word_counts(struct word_count *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *fp;
    char line[1000];
    char word[MAX_WORD_LEN];
    struct word_count word_counts[1000];
    int num_words = 0;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        int i = 0;
        while (i < strlen(line)) {
            if (isalpha(line[i])) {
                if (num_words >= 1000) {
                    printf("Error: Too many unique words.\n");
                    fclose(fp);
                    return 1;
                }
                strcpy(word, "");
                while (isalpha(line[i])) {
                    strcat(word, line[i]);
                    i++;
                }
                if (strcmp(word, "")!= 0) {
                    strcpy(word_counts[num_words].word, word);
                    word_counts[num_words].count = 1;
                    num_words++;
                }
            } else {
                i++;
            }
        }
    }

    fclose(fp);

    merge_sort_word_counts(word_counts, 0, num_words - 1);

    printf("Word counts:\n");
    print_word_counts(word_counts, num_words);

    return 0;
}