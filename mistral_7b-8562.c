//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

void count_words(const char *str, size_t *count, int *last_was_space);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char buffer[MAX_BUFFER_SIZE];
    size_t word_count = 0;
    int last_was_space = 1;

    while (fgets(buffer, sizeof(buffer), file)) {
        count_words(buffer, &word_count, &last_was_space);
    }

    fclose(file);

    printf("Number of words: %zu\n", word_count);

    return 0;
}

void count_words(const char *str, size_t *count, int *last_was_space) {
    static size_t local_word_count = 0;

    if (*str == '\0') {
        if (!last_was_space) {
            *count += local_word_count + 1;
            local_word_count = 0;
        }
        return;
    }

    int is_space = isspace((unsigned char) *str);

    if (is_space && !last_was_space) {
        local_word_count++;
    }

    last_was_space = is_space;

    count_words(str + 1, count, last_was_space);
}