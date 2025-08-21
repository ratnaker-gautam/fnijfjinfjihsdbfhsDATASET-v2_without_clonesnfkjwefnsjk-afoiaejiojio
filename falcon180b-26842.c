//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define WORD_MAX_LENGTH 100

typedef struct {
    char word[WORD_MAX_LENGTH];
    int count;
} WordCount;

void init_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        word_counts[i].count = 0;
        strcpy(word_counts[i].word, "");
    }
}

void add_word(WordCount *word_counts, int num_words, char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
    strcpy(word_counts[num_words - 1].word, word);
    word_counts[num_words - 1].count++;
}

void print_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE *file;
    char line[1024];
    char word[WORD_MAX_LENGTH];
    int num_words = 0;
    WordCount word_counts[MAX_WORDS];

    init_word_counts(word_counts, MAX_WORDS);

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, " \t\r\n\f\v.,!?;:\"'");
        while (token!= NULL) {
            strcpy(word, token);
            tolower(word);
            add_word(word_counts, num_words, word);
            token = strtok(NULL, " \t\r\n\f\v.,!?;:\"'");
        }
    }

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}