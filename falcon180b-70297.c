//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void add_word(Word *word_list, int *num_words, char *word);
void print_word_list(Word *word_list, int num_words);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    Word word_list[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            add_word(word_list, &num_words, token);
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);

    print_word_list(word_list, num_words);

    return 0;
}

void add_word(Word *word_list, int *num_words, char *word) {
    int i;
    for (i = 0; i < *num_words; i++) {
        if (strcmp(word_list[i].word, word) == 0) {
            word_list[i].count++;
            return;
        }
    }
    if (*num_words == MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(word_list[*num_words].word, word);
    word_list[*num_words].count = 1;
    (*num_words)++;
}

void print_word_list(Word *word_list, int num_words) {
    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_list[i].word, word_list[i].count);
    }
}