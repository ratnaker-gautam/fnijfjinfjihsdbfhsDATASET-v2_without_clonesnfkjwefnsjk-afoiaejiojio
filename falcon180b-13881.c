//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 32
#define MAX_WORDS 1000

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

void add_word(struct word *words, int num_words, const char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Too many words!\n");
        exit(1);
    }
    strncpy(words[num_words].word, word, MAX_WORD_LENGTH);
    words[num_words].count = 1;
    num_words++;
}

void print_words(struct word *words, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int in_word = false;
    struct word words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            in_word = true;
            strncpy(word, &ch, 1);
        } else if (in_word) {
            in_word = false;
            add_word(words, num_words, word);
        }
    }

    if (in_word) {
        add_word(words, num_words, word);
    }

    print_words(words, num_words);

    fclose(file);
    return 0;
}