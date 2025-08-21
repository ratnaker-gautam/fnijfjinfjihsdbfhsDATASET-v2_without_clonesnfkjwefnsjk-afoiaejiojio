//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count_t;

void insert_word(word_count_t *word_counts, int num_words, char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
    strcpy(word_counts[num_words].word, word);
    word_counts[num_words].count = 1;
    num_words++;
}

void print_word_counts(word_count_t *word_counts, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char buffer[MAX_WORD_LENGTH];
    word_count_t word_counts[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(buffer, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(buffer, " \t\n\r\f\v.,!?;:\"'");
        while (word!= NULL) {
            insert_word(word_counts, num_words, word);
            word = strtok(NULL, " \t\n\r\f\v.,!?;:\"'");
        }
    }

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}