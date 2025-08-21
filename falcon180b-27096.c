//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32
#define MAX_WORD_COUNT 1000

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct word_count *word_table;
int word_count;

void init_word_table() {
    word_table = (struct word_count *) malloc(MAX_WORD_COUNT * sizeof(struct word_count));
    if (word_table == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for word table.\n");
        exit(1);
    }
    memset(word_table, 0, MAX_WORD_COUNT * sizeof(struct word_count));
    word_count = 0;
}

void add_word(char *word) {
    int i;
    for (i = 0; i < word_count; i++) {
        if (strcmp(word_table[i].word, word) == 0) {
            word_table[i].count++;
            return;
        }
    }
    if (word_count >= MAX_WORD_COUNT) {
        fprintf(stderr, "Error: Word table is full.\n");
        exit(1);
    }
    strcpy(word_table[word_count].word, word);
    word_table[word_count].count = 1;
    word_count++;
}

void print_word_table() {
    int i;
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_table[i].word, word_table[i].count);
    }
}

void process_line(char *line) {
    char *word;
    char *p = line;
    while ((word = strtok(p, " \t\r\n"))!= NULL) {
        add_word(word);
        p = NULL;
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    if (argc < 2) {
        fprintf(stderr, "Usage: %s logfile\n", argv[0]);
        exit(1);
    }
    init_word_table();
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Failed to open logfile.\n");
        exit(1);
    }
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        process_line(line);
    }
    fclose(fp);
    print_word_table();
    return 0;
}