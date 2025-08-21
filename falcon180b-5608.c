//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} word_t;

void read_file(char *filename, word_t *words, int *num_words) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: cannot open file %s\n", filename);
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        int len = strlen(line);
        char *word = line;
        while (isspace(*word)) {
            word++;
        }
        int i = 0;
        while (i < len &&!isspace(line[i])) {
            words[(*num_words)++] = (word_t){.word = word,.frequency = 1};
            i++;
            while (i < len && isalnum(line[i])) {
                i++;
            }
            word = &line[i];
        }
    }

    fclose(fp);
}

void sort_words(word_t *words, int num_words) {
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                word_t temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void print_word_frequencies(word_t *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    word_t words[MAX_WORDS];
    int num_words = 0;

    read_file(argv[1], words, &num_words);

    if (num_words > MAX_WORDS) {
        printf("Error: too many unique words in file\n");
        return 1;
    }

    sort_words(words, num_words);

    print_word_frequencies(words, num_words);

    return 0;
}