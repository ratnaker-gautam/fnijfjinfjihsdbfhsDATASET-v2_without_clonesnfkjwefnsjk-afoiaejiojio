//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define MAX_LINE_LENGTH 1000
#define WORD_DELIMITERS " ,.!?:;\"(){}[]%$\t\n"

bool is_delimiter(char c) {
    return strchr(WORD_DELIMITERS, c) != NULL;
}

int count_words(const char *line) {
    int num_words = 0;
    bool in_word = false;

    for (const char *p = line; *p; ++p) {
        if (is_delimiter(*p)) {
            if (in_word) {
                ++num_words;
                in_word = false;
            }
            continue;
        }
        in_word = true;
    }

    if (in_word) {
        ++num_words;
    }

    return num_words;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char buffer[MAX_LINE_LENGTH];
    int num_words = 0;
    int lines = 0;

    while (fgets(buffer, MAX_LINE_LENGTH, file) != NULL) {
        int words_on_line = count_words(buffer);
        num_words += words_on_line;
        ++lines;
    }

    printf("Number of words: %d\n", num_words);
    printf("Number of lines: %d\n", lines);

    fclose(file);
    return 0;
}