//Falcon-180B DATASET v1.0 Category: Recursive ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

typedef struct {
    char *word;
    int count;
} WordCount;

void read_file(FILE *file, char *line, int line_number) {
    if (fgets(line, MAX_LINE_LENGTH, file) == NULL) {
        fprintf(stderr, "Error reading line %d\n", line_number);
        exit(1);
    }
}

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void count_words(char *line, int *word_count, WordCount words[]) {
    char *word = strtok(line, " \t\n\r\f\v");
    while (word!= NULL) {
        int i;
        for (i = 0; i < *word_count; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == *word_count) {
            words[*word_count] = (WordCount){word, 1};
            (*word_count)++;
        }
        word = strtok(NULL, " \t\n\r\f\v");
    }
}

void print_word_counts(int word_count, WordCount words[]) {
    qsort(words, word_count, sizeof(WordCount), compare_words);
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file '%s'\n", argv[1]);
        return 1;
    }

    int line_number = 1;
    char line[MAX_LINE_LENGTH];
    int word_count = 0;
    WordCount words[MAX_WORD_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        read_file(file, line, line_number);
        count_words(line, &word_count, words);
        line_number++;
    }

    print_word_counts(word_count, words);

    return 0;
}