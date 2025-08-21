//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] += 'a' - 'A';
        }
    }
}

bool contains_word(WordCount *wordCounts, int totalWords, const char *word) {
    for (int i = 0; i < totalWords; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            return true;
        }
    }
    return false;
}

int get_word_index(WordCount *wordCounts, int totalWords, const char *word) {
    for (int i = 0; i < totalWords; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void add_word(WordCount *wordCounts, int *totalWords, const char *word) {
    int index = get_word_index(wordCounts, *totalWords, word);
    if (index != -1) {
        wordCounts[index].count++;
    } else {
        strncpy(wordCounts[*totalWords].word, word, MAX_WORD_LENGTH);
        wordCounts[*totalWords].count = 1;
        (*totalWords)++;
    }
}

void print_word_counts(WordCount *wordCounts, int totalWords) {
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    WordCount wordCounts[MAX_WORDS];
    int totalWords = 0;
    char word[MAX_WORD_LENGTH];

    while (fscanf(file, "%99s", word) == 1) {
        to_lowercase(word);
        add_word(wordCounts, &totalWords, word);
    }

    fclose(file);
    print_word_counts(wordCounts, totalWords);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    process_file(argv[1]);

    return EXIT_SUCCESS;
}