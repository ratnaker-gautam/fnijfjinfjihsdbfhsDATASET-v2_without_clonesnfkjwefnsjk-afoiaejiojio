//Falcon-180B DATASET v1.0 Category: Text processing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

int compare_words(const void *a, const void *b) {
    const Word *word1 = a;
    const Word *word2 = b;

    return strcmp(word1->word, word2->word);
}

void read_file(FILE *file, Word *words, int *word_count) {
    char ch;
    bool in_word = false;
    char word[MAX_WORD_LEN];
    int word_len = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            in_word = true;
            word[word_len++] = tolower(ch);
        } else if (in_word) {
            in_word = false;
            word[word_len] = '\0';
            add_word(words, word_count, word);
        }
    }

    if (in_word) {
        word[word_len] = '\0';
        add_word(words, word_count, word);
    }
}

void add_word(Word *words, int *word_count, const char *word) {
    for (int i = 0; i < *word_count; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    if (*word_count >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }

    strncpy(words[*word_count].word, word, MAX_WORD_LEN);
    words[*word_count].count = 1;
    (*word_count)++;
}

void print_word_counts(const Word *words, int word_count) {
    qsort(words, word_count, sizeof(Word), compare_words);

    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *file;
    Word words[MAX_WORDS];
    int word_count = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    read_file(file, words, &word_count);
    fclose(file);

    print_word_counts(words, word_count);

    return 0;
}