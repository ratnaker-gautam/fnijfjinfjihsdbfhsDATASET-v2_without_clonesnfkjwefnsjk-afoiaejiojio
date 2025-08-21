//Falcon-180B DATASET v1.0 Category: Text processing ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, char *text) {
    char ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        text[i++] = ch;
    }

    text[i] = '\0';
}

void tokenize(char *text, char *delimiters, WordCount *word_counts, int num_words) {
    char *token = strtok(text, delimiters);
    int i = 0;

    while (token!= NULL && i < num_words) {
        strcpy(word_counts[i].word, token);
        word_counts[i++].count = 1;

        token = strtok(NULL, delimiters);
    }
}

void count_words(char *text, WordCount *word_counts, int num_words) {
    char *delimiters = " \t\n\r\f\v.,!?;:\"'()[]{}<>";
    int i;

    for (i = 0; i < num_words; i++) {
        word_counts[i].count = 0;
    }

    tokenize(text, delimiters, word_counts, num_words);
}

void print_word_counts(WordCount *word_counts, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char text[1000000];
    WordCount word_counts[100];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    read_file(file, text);
    fclose(file);

    count_words(text, word_counts, num_words);
    print_word_counts(word_counts, num_words);

    return 0;
}