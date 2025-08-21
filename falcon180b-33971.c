//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void add_word(WordCount *word_counts, int num_words, char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, word_counts[i].word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    strcpy(word_counts[num_words].word, word);
    word_counts[num_words].count = 1;
    num_words++;
}

void print_word_counts(WordCount *word_counts, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int in_word = 0;
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            in_word = 1;
            word[0] = tolower(ch);
            word[1] = '\0';
        } else if (in_word) {
            in_word = 0;
            add_word(word_counts, num_words, word);
        }
    }

    if (in_word) {
        add_word(word_counts, num_words, word);
    }

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}