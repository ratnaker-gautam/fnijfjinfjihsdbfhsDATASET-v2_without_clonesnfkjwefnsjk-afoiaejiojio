//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_NUM_WORDS 256

typedef struct {
    char *word;
    int count;
} WordCount;

void add_word(WordCount *word_counts, int num_words, char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
    if (num_words >= MAX_NUM_WORDS) {
        printf("Error: Too many unique words.\n");
        exit(1);
    }
    word_counts[num_words].word = strdup(word);
    word_counts[num_words].count = 1;
    num_words++;
}

void print_word_counts(WordCount *word_counts, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int num_words = 0;
    WordCount word_counts[MAX_NUM_WORDS];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *token = strtok(line, ",.?!;:\"'");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > MAX_WORD_LENGTH) {
                printf("Warning: Word '%s' is too long and will be truncated.\n", token);
                len = MAX_WORD_LENGTH - 1;
            }
            strncpy(word, token, len);
            word[len] = '\0';
            add_word(word_counts, num_words, word);
            token = strtok(NULL, ",.?!;:\"'");
        }
    }

    print_word_counts(word_counts, num_words);

    fclose(fp);
    return 0;
}