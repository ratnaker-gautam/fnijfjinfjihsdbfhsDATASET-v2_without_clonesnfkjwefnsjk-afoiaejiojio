//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_file(FILE *fp, struct word_count *word_counts, int *word_count_size) {
    char line[1024];
    char *word;
    int i = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            if (i >= *word_count_size) {
                *word_count_size += MAX_WORDS;
                word_counts = realloc(word_counts, sizeof(struct word_count) * *word_count_size);
            }
            strncpy(word_counts[i].word, word, MAX_WORD_LENGTH);
            word_counts[i].count++;
            i++;
            word = strtok(NULL, ",.!?;:");
        }
    }
}

void print_word_counts(struct word_count *word_counts, int word_count_size) {
    for (int i = 0; i < word_count_size; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    struct word_count *word_counts = NULL;
    int word_count_size = 0;

    read_file(fp, word_counts, &word_count_size);

    fclose(fp);

    printf("Word Counts:\n");
    print_word_counts(word_counts, word_count_size);

    return 0;
}