//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define WORD_DELIMITERS " \t\n\r,;.!?:\"(){}[]<>"

int count_words(const char *line);
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    int total_words = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, file)) {
        total_words += count_words(line);
    }

    fclose(file);
    printf("Total words in file: %d\n", total_words);

    return 0;
}

int count_words(const char *line) {
    int word_count = 0;
    bool in_word = false;

    for (const char *c = line; *c; ++c) {
        if (isspace(*c)) {
            in_word = false;
            continue;
        }

        if (!in_word) {
            if (*c == WORD_DELIMITERS[0]) {
                continue;
            }
            in_word = true;
        }

        ++word_count;
    }

    return word_count;
}