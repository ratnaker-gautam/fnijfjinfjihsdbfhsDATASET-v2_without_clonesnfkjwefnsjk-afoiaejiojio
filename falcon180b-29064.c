//Falcon-180B DATASET v1.0 Category: Text processing ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void process_line(char *line, WordCount *word_counts, int num_word_counts) {
    char *word;
    char *token;
    int i;
    int j;

    token = strtok(line, " ");
    while (token!= NULL) {
        if (strlen(token) > 0) {
            for (i = 0; i < num_word_counts; i++) {
                if (strcmp(token, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_word_counts) {
                if (num_word_counts >= MAX_NUM_WORDS) {
                    printf("Error: Too many words.\n");
                    exit(1);
                }
                strcpy(word_counts[num_word_counts].word, token);
                word_counts[num_word_counts].count = 1;
                num_word_counts++;
            }
        }
        token = strtok(NULL, " ");
    }
}

void print_word_counts(WordCount *word_counts, int num_word_counts) {
    int i;

    for (i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    WordCount word_counts[MAX_NUM_WORDS];
    int num_word_counts;

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Cannot open file.\n");
        exit(1);
    }

    num_word_counts = 0;
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        process_line(line, word_counts, num_word_counts);
    }

    fclose(fp);

    print_word_counts(word_counts, num_word_counts);

    return 0;
}