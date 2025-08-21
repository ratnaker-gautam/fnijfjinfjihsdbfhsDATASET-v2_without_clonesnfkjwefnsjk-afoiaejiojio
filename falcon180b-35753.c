//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word_t {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_file(FILE *file, struct word_t *words, int *num_words) {
    char line[MAX_WORD_LENGTH];
    char *token;
    int i = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)) {
        token = strtok(line, ",.?!;:");
        while (token) {
            strcpy(words[i].word, token);
            words[i].count = 1;
            i++;
            if (i >= MAX_WORDS) {
                printf("Error: too many words in file.\n");
                exit(1);
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    *num_words = i;
}

void print_word_counts(struct word_t *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    struct word_t words[MAX_WORDS];
    int num_words = 0;

    read_file(file, words, &num_words);

    fclose(file);

    print_word_counts(words, num_words);

    return 0;
}