//Falcon-180B DATASET v1.0 Category: Data mining ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compare_word_counts(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *) a;
    WordCount *wc2 = (WordCount *) b;
    return wc2->count - wc1->count;
}

int main() {
    FILE *fp;
    char line[1000];
    char word[MAX_WORD_LEN];
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, 1000, fp)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v,.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: too many unique words.\n");
                    exit(1);
                }
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    qsort(word_counts, num_words, sizeof(WordCount), compare_word_counts);

    printf("Word counts:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}