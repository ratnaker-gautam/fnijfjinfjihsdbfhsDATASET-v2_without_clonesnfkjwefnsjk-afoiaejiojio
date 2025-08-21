//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define WORD_LEN 100

struct word_count {
    char word[WORD_LEN];
    int count;
};

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void process_line(char *line, struct word_count *word_counts, int count) {
    char *word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < count; i++) {
            if (strcmp(word_counts[i].word, word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (i == count) {
            if (count == MAX_WORDS) {
                printf("Max word limit reached\n");
                exit(1);
            }
            strcpy(word_counts[count].word, word);
            word_counts[count].count = 1;
            count++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[512];
    struct word_count word_counts[MAX_WORDS];
    int count = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        process_line(line, word_counts, count);
    }

    fclose(fp);

    qsort(word_counts, count, sizeof(struct word_count), compare_words);

    printf("Word count:\n");
    for (int i = 0; i < count; i++) {
        printf("%-15s %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}