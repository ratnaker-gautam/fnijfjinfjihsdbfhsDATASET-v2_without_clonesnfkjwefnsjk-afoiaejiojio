//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

typedef struct {
    size_t words;
    size_t chars;
} counter_t;

bool is_delimiter(char c) {
    return (isspace(c) || c == '\n');
}

size_t split_line(const char *line, size_t len, counter_t *counter) {
    size_t i = 0, num_words = 0;
    bool in_word = false;

    while (i < len) {
        if (is_delimiter(line[i])) {
            if (in_word) {
                counter->words++;
                in_word = false;
            }
            i++;
            continue;
        }
        if (line[i] != '\0') {
            if (!in_word) {
                counter->words++;
                in_word = true;
            }
            counter->chars++;
            i++;
        } else {
            break;
        }
    }

    if (in_word) {
        counter->words++;
    }

    return num_words + 1;
}

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[4096];
    size_t bytes_read;
    counter_t counter = {0};

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while ((bytes_read = fread(buffer, sizeof(char), sizeof(buffer), file)) > 0) {
        size_t i = 0;
        size_t line_len = bytes_read;

        while (i < line_len && buffer[i] != '\n' && buffer[i] != '\0') {
            i++;
        }

        if (i < line_len) {
            buffer[i] = '\0';
        }

        size_t num_words = split_line(buffer, i, &counter);
        line_len -= i;
        i = 0;

        fseek(file, line_len, SEEK_CUR);
    }

    fclose(file);

    printf("File \"%s\" contains:\n", argv[1]);
    printf("  %llu words.\n", counter.words);
    printf("  %llu characters.\n", counter.chars);

    return 0;
}