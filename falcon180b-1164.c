//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100
#define MAX_WORD_COUNT 1000
#define MAX_FILE_SIZE 1000000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

void read_file(FILE *file, WordCount *word_counts, int num_words) {
    char ch;
    int i = 0;
    while (fscanf(file, "%c", &ch)!= EOF) {
        if (isalpha(ch)) {
            if (i >= num_words) {
                printf("Error: Too many words in file.\n");
                exit(1);
            }
            strcpy(word_counts[i].word, "");
            while (isalpha(ch)) {
                strcat(word_counts[i].word, ch);
                ch = fgetc(file);
            }
            word_counts[i++].count = 1;
        }
    }
}

void write_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    int num_words = 0;
    while (fscanf(file, "%c", &argv[1][num_words])!= EOF) {
        num_words++;
    }

    WordCount *word_counts = malloc(num_words * sizeof(WordCount));
    if (word_counts == NULL) {
        printf("Error: Could not allocate memory.\n");
        return 1;
    }

    read_file(file, word_counts, num_words);

    write_word_counts(word_counts, num_words);

    for (int i = 0; i < num_words; i++) {
        free(word_counts[i].word);
    }
    free(word_counts);

    return 0;
}