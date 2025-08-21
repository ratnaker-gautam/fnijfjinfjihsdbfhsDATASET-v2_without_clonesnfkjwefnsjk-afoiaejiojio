//Falcon-180B DATASET v1.0 Category: Data mining ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

void init_word_count(struct word_count *wc) {
    memset(wc, 0, sizeof(struct word_count));
}

int compare_word_counts(const void *a, const void *b) {
    struct word_count *wc1 = (struct word_count *)a;
    struct word_count *wc2 = (struct word_count *)b;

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
    char line[1000];
    char word[MAX_WORD_LENGTH];
    struct word_count wc[MAX_WORDS];
    int num_words = 0;
    int i;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH;
            }
            strncpy(word, token, len);
            word[len] = '\0';
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, wc[i].word) == 0) {
                    wc[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: Too many unique words.\n");
                    exit(1);
                }
                init_word_count(&wc[num_words]);
                strncpy(wc[num_words].word, word, MAX_WORD_LENGTH);
                wc[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    qsort(wc, num_words, sizeof(struct word_count), compare_word_counts);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", wc[i].word, wc[i].count);
    }

    return 0;
}