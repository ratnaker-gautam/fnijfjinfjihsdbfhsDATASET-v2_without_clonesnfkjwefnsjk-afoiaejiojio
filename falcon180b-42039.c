//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count_t;

void add_word(word_count_t *word_counts, int num_words, const char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
    if (num_words < MAX_WORDS) {
        strcpy(word_counts[num_words].word, word);
        word_counts[num_words].count = 1;
        num_words++;
    }
}

void print_word_counts(const word_count_t *word_counts, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    word_count_t word_counts[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i, j;
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                j = 0;
                while (isalpha(line[i + j])) {
                    word[j] = tolower(line[i + j]);
                    j++;
                }
                word[j] = '\0';
                add_word(word_counts, num_words, word);
            }
        }
    }

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}