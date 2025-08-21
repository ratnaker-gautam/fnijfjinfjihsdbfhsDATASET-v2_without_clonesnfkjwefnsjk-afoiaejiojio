//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_log_file(FILE *fp, struct WordCount *word_counts, int num_word_counts) {
    char line[MAX_LINE_LENGTH];
    char *word;
    int word_len;
    int i;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        word = line;
        while ((word_len = strlen(word)) > 0) {
            word[word_len - 1] = '\0'; // remove newline character
            for (i = 0; i < num_word_counts; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_word_counts) { // new word
                if (num_word_counts >= MAX_WORD_LENGTH) {
                    printf("Error: maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(word_counts[num_word_counts].word, word);
                word_counts[num_word_counts].count = 1;
                num_word_counts++;
            }
            word += word_len + 1; // skip word and space
        }
    }
}

void print_word_counts(struct WordCount *word_counts, int num_word_counts) {
    int i;

    for (i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    struct WordCount word_counts[MAX_WORD_LENGTH];
    int num_word_counts = 0;

    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open log file.\n");
        return 1;
    }

    read_log_file(fp, word_counts, num_word_counts);
    fclose(fp);

    print_word_counts(word_counts, num_word_counts);

    return 0;
}