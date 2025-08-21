//Falcon-180B DATASET v1.0 Category: Data mining ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WORDS 5000
#define MIN_WORD_LEN 3
#define MAX_WORD_LEN 20

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

void read_file(char *filename, struct word_count *word_counts) {
    FILE *fp = fopen(filename, "r");
    char line[1000];
    char word[MAX_WORD_LEN];
    int word_len;
    int i;

    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    for (i = 0; i < MAX_WORDS; i++) {
        word_counts[i].count = 0;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            word_len = strlen(token);
            if (word_len >= MIN_WORD_LEN && word_len <= MAX_WORD_LEN) {
                strncpy(word, token, MAX_WORD_LEN);
                word[word_len] = '\0';
                for (i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(word, word_counts[i].word) == 0) {
                        word_counts[i].count++;
                        break;
                    }
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);
}

void display_word_counts(struct word_count *word_counts) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    struct word_count word_counts[MAX_WORDS];

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    read_file(argv[1], word_counts);
    display_word_counts(word_counts);

    return 0;
}