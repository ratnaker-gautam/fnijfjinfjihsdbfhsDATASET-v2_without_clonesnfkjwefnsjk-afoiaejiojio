//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count_t;

void add_word(word_count_t *word_counts, char *word) {
    int i;

    for (i = 0; i < MAX_WORDS - 1; i++) {
        if (word_counts[i].word[0] == '\0') {
            strcpy(word_counts[i].word, word);
            word_counts[i].count = 1;
            return;
        }
    }
}

void update_word_count(word_count_t *word_counts, char *word) {
    int i;

    for (i = 0; i < MAX_WORDS - 1; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
}

void print_word_counts(word_count_t *word_counts) {
    int i;

    for (i = 0; i < MAX_WORDS - 1; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    char line[1000];
    FILE *file;
    word_count_t word_counts[MAX_WORDS];
    int i;

    memset(word_counts, 0, sizeof(word_counts));

    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.!?;:");

        while (word!= NULL) {
            add_word(word_counts, word);
            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    if (feof(file)) {
        printf("Error reading file.\n");
        return 1;
    }

    print_word_counts(word_counts);

    return 0;
}