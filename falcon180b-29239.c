//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct word_count {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void read_file(FILE *fp, char *filename, WordCount *word_counts) {
    char line[1024];
    char *word;
    int i = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, ",.?!;:\"'");
        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: Too many words in file.\n");
                exit(1);
            }
            strcpy(word_counts[i].word, word);
            word_counts[i].count = 1;
            i++;
            word = strtok(NULL, ",.?!;:\"'");
        }
    }
}

void print_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (word_counts[i].count > 1) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    WordCount word_counts[MAX_WORDS];
    read_file(fp, argv[1], word_counts);

    int num_words = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word[0]!= '\0') {
            num_words++;
        }
    }

    print_word_counts(word_counts, num_words);

    fclose(fp);
    return 0;
}