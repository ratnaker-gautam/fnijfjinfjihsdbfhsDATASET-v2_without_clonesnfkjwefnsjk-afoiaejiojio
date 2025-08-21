//Falcon-180B DATASET v1.0 Category: Data mining ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

struct word_t {
    char word[MAX_WORD_LEN];
    int count;
};

void read_data(FILE *fp, struct word_t *word_list, int *num_words) {
    char line[1024];
    char *token;
    int i = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: Max words limit reached.\n");
                exit(1);
            }
            strcpy(word_list[i].word, token);
            word_list[i].count = 1;
            i++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    *num_words = i;
}

void sort_words(struct word_t *word_list, int num_words) {
    int i, j;
    for (i = 0; i < num_words - 1; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (strcmp(word_list[i].word, word_list[j].word) > 0) {
                struct word_t temp = word_list[i];
                word_list[i] = word_list[j];
                word_list[j] = temp;
            }
        }
    }
}

void print_word_list(struct word_t *word_list, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_list[i].word, word_list[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    struct word_t word_list[MAX_WORDS];
    int num_words = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Cannot open file.\n");
        return 1;
    }

    read_data(fp, word_list, &num_words);
    fclose(fp);

    sort_words(word_list, num_words);
    print_word_list(word_list, num_words);

    return 0;
}