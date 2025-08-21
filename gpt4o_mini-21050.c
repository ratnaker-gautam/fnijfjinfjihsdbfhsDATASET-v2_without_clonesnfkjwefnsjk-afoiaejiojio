//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024

void print_usage() {
    printf("Usage: word_count <filename>\n");
    printf("Count words, lines, and characters in a given file.\n");
}

int is_whitespace(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

void count_file_content(const char *filename, int *lines, int *words, int *characters) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    int in_word = 0;
    char ch;
    *lines = *words = *characters = 0;

    while ((ch = fgetc(file)) != EOF) {
        (*characters)++;
        if (ch == '\n') {
            (*lines)++;
        }
        if (is_whitespace(ch)) {
            if (in_word) {
                in_word = 0;
                (*words)++;
            }
        } else {
            in_word = 1;
        }
    }
    if (in_word) {
        (*words)++;  // Account for the last word if it was not followed by whitespace
    }

    // Handle empty file case
    if (*characters == 0) {
        *lines = 0;
        *words = 0;
    }

    fclose(file);
}

void print_counts(const char *filename, int lines, int words, int characters) {
    printf("File: %s\n", filename);
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", characters);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    int lines = 0;
    int words = 0;
    int characters = 0;

    count_file_content(filename, &lines, &words, &characters);
    print_counts(filename, lines, words, characters);

    return EXIT_SUCCESS;
}