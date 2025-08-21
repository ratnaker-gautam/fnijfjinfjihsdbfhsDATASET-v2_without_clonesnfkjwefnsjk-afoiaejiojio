//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void add_word(Word *words, int count, char *word) {
    if (count < MAX_WORDS) {
        strcpy(words[count].word, word);
        words[count].count = 1;
        count++;
    }
}

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_word_counts(Word *words, int count) {
    qsort(words, count, sizeof(Word), compare_words);

    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *file;
    char ch;
    int in_word = 0;
    char word[WORD_LENGTH];
    Word words[MAX_WORDS];
    int count = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalnum(ch)) {
            in_word = 1;
            strncat(word, &ch, 1);
        } else if (in_word) {
            add_word(words, count, word);
            in_word = 0;
        }
    }

    if (in_word) {
        add_word(words, count, word);
    }

    fclose(file);

    print_word_counts(words, count);

    return 0;
}