//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH_MAX 50

typedef struct {
    char word[WORD_LENGTH_MAX];
    int count;
} WordCount;

void read_file(FILE *fp, WordCount *word_counts, int num_words) {
    char ch;
    char word[WORD_LENGTH_MAX];
    int i, j;

    word[0] = '\0';

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            strcat(word, tolower(ch));
        } else if (word[0]!= '\0') {
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: Too many words in file.\n");
                    exit(1);
                }

                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }

            word[0] = '\0';
        }
    }
}

void write_file(FILE *fp, WordCount *word_counts, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        fprintf(fp, "%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");

    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    read_file(fp, word_counts, num_words);

    fclose(fp);

    write_file(stdout, word_counts, num_words);

    return 0;
}