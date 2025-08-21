//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 50
#define MAX_WORD_NUM 1000

typedef struct _word_count {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void init_word_count_table(WordCount table[]) {
    for (int i = 0; i < MAX_WORD_NUM; i++) {
        table[i].count = 0;
        strcpy(table[i].word, "");
    }
}

void add_word(WordCount table[], char word[], int *word_num) {
    int i;
    for (i = 0; i < *word_num; i++) {
        if (strcmp(table[i].word, word) == 0) {
            table[i].count++;
            return;
        }
    }
    strcpy(table[*word_num].word, word);
    table[*word_num].count = 1;
    (*word_num)++;
}

void print_word_count_table(WordCount table[], int word_num) {
    printf("Word count table:\n");
    printf("-----------------\n");
    for (int i = 0; i < word_num; i++) {
        printf("%s : %d\n", table[i].word, table[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    int word_num = 0;
    WordCount table[MAX_WORD_NUM];

    init_word_count_table(table);

    if (argc < 2) {
        printf("Usage: %s log_file\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(word, token);
            add_word(table, word, &word_num);
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    print_word_count_table(table, word_num);

    return 0;
}