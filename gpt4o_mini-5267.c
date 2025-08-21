//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int compare(const void *a, const void *b) {
    return ((WordFrequency *)b)->count - ((WordFrequency *)a)->count;
}

void add_word(WordFrequency *words, int *size, const char *new_word) {
    for (int i = 0; i < *size; i++) {
        if (strcmp(words[i].word, new_word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (*size < MAX_WORDS) {
        strcpy(words[*size].word, new_word);
        words[*size].count = 1;
        (*size)++;
    }
}

void print_word_frequencies(WordFrequency *words, int size) {
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void read_file_and_count_words(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return;
    }

    WordFrequency words[MAX_WORDS] = {0};
    int size = 0;

    char buffer[256];
    while (fscanf(file, "%255s", buffer) != EOF) {
        to_lowercase(buffer);
        add_word(words, &size, buffer);
    }

    fclose(file);

    qsort(words, size, sizeof(WordFrequency), compare);
    print_word_frequencies(words, size);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    read_file_and_count_words(argv[1]);
    return 0;
}