//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define BUFFER_SIZE 1024

int count_words(const char *str);
int count_lines(const char *str);
int count_characters(const char *str);

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[BUFFER_SIZE];
    size_t total_words = 0, total_lines = 0, total_chars = 0;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    while (fgets(buffer, BUFFER_SIZE, file)) {
        total_lines += count_lines(buffer);
        total_words += count_words(buffer);
        total_chars += count_characters(buffer);
    }

    fclose(file);

    printf("Lines: %zu\n", total_lines);
    printf("Words: %zu\n", total_words);
    printf("Characters: %zu\n", total_chars);

    return EXIT_SUCCESS;
}

int count_words(const char *str) {
    int in_word = 0;
    int count = 0;

    while (*str) {
        if (isspace(*str)) {
            if (in_word) {
                in_word = 0;
            }
        } else {
            if (!in_word) {
                in_word = 1;
                count++;
            }
        }
        str++;
    }
    return count;
}

int count_lines(const char *str) {
    int count = 0;

    while (*str) {
        if (*str == '\n') {
            count++;
        }
        str++;
    }
    return count + (*str == '\0' ? 0 : 1); // Count final line if necessary
}

int count_characters(const char *str) {
    int count = 0;

    while (*str) {
        count++;
        str++;
    }
    return count;
}