//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000000

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int count;
} WordCount;

void add_word(WordCount *word_counts, int count, char *word) {
    int i;
    for (i = 0; i < count && i < MAX_WORD_COUNT; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
    if (i < MAX_WORD_COUNT) {
        strcpy(word_counts[i].word, word);
        word_counts[i].count = 1;
    }
}

void print_word_counts(WordCount *word_counts, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH + 1];
    WordCount word_counts[MAX_WORD_COUNT];
    int count = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isspace(ch)) {
            if (strlen(word) > 0) {
                add_word(word_counts, count, word);
                memset(word, 0, strlen(word));
            }
        } else {
            strncat(word, &ch, 1);
        }
    }

    if (strlen(word) > 0) {
        add_word(word_counts, count, word);
    }

    fclose(file);

    print_word_counts(word_counts, count);

    return 0;
}