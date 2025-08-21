//Falcon-180B DATASET v1.0 Category: Text processing ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} word_count_t;

void read_file(FILE *file, char *buffer, int max_size) {
    int ch;
    int index = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (index >= max_size - 1) {
            fprintf(stderr, "Error: Buffer overflow\n");
            exit(1);
        }

        buffer[index++] = ch;
    }

    buffer[index] = '\0';
}

void tokenize(char *buffer, word_count_t *word_counts, int num_word_counts) {
    char *token;
    int i = 0;

    token = strtok(buffer, ",.?!;:");

    while (token!= NULL) {
        if (i >= num_word_counts) {
            fprintf(stderr, "Error: Too many words\n");
            exit(1);
        }

        strcpy(word_counts[i].word, token);
        word_counts[i].count = 1;

        i++;

        token = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(word_count_t *word_counts, int num_word_counts) {
    int i;

    for (i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[MAX_WORD_LEN * 100];
    word_count_t word_counts[MAX_WORDS];
    int num_word_counts = 0;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file\n");
        return 1;
    }

    read_file(file, buffer, sizeof(buffer));

    fclose(file);

    tokenize(buffer, word_counts, MAX_WORDS);

    print_word_counts(word_counts, num_word_counts);

    return 0;
}