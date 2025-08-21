//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define WORD_DELIMITERS " ,.!?\"':;(){}<>@#$%^&*_=+[]|\\\\/-`~`"

bool is_delimiter(char c) {
    size_t i;
    for (i = 0; i < strlen(WORD_DELIMITERS); ++i) {
        if (WORD_DELIMITERS[i] == c) {
            return true;
        }
    }
    return false;
}

size_t count_words(const char *line) {
    size_t current_word_length = 0;
    size_t word_count = 0;
    bool in_word = false;

    for (size_t i = 0; line[i] != '\0'; ++i) {
        if (isspace(line[i])) {
            if (in_word) {
                ++word_count;
                current_word_length = 0;
                in_word = false;
            }
        } else {
            if (!in_word) {
                current_word_length = 1;
            }
            in_word = true;
        }

        if (current_word_length < MAX_LINE_LENGTH) {
            current_word_length += 1;
        }
    }

    if (in_word) {
        ++word_count;
    }

    return word_count;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    size_t total_word_count = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        total_word_count += count_words(line);
    }

    fclose(file);

    printf("Total word count: %lu\n", total_word_count);

    return EXIT_SUCCESS;
}