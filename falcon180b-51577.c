//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1000
#define MAX_WORD_LEN 100

typedef struct {
    char *word;
    int count;
} WordCount;

void read_file(const char *filename, char *buffer) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: cannot open file %s\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        strcat(buffer, line);
        strcat(buffer, " ");
    }

    fclose(fp);
}

void count_words(char *buffer, WordCount *word_count, int num_words) {
    char *word = strtok(buffer, " ");
    while (word!= NULL && num_words > 0) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, word_count[i].word) == 0) {
                word_count[i].count++;
                break;
            }
        }

        if (i == num_words) {
            if (num_words == MAX_WORD_LEN) {
                fprintf(stderr, "Error: too many words to count\n");
                exit(1);
            }

            word_count[num_words].word = strdup(word);
            word_count[num_words].count = 1;
            num_words++;
        }

        word = strtok(NULL, " ");
    }
}

void print_word_counts(WordCount *word_count, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_count[i].word, word_count[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    char buffer[MAX_LINE_LEN * 2];
    read_file(argv[1], buffer);

    WordCount word_count[MAX_WORD_LEN];
    int num_words = 0;

    count_words(buffer, word_count, num_words);
    print_word_counts(word_count, num_words);

    return 0;
}