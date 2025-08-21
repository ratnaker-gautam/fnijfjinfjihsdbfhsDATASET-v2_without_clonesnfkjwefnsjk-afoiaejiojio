//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_word_char(char ch) {
    return isalpha(ch) || ch == '\'';
}

int count_words(const char *line) {
    int in_word = 0;
    int word_count = 0;
    for (int i = 0; line[i]; i++) {
        if (is_word_char(line[i])) {
            if (!in_word) {
                in_word = 1; // Entered a word
                word_count++;
            }
        } else {
            in_word = 0; // Exited a word
        }
    }
    return word_count;
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int total_words = 0;
    while (fgets(line, sizeof(line), file)) {
        char lower_line[MAX_LINE_LENGTH];
        strcpy(lower_line, line);
        to_lowercase(lower_line);
        int words_in_line = count_words(lower_line);
        total_words += words_in_line;
    }

    fclose(file);
    printf("The total word count in \"%s\" is: %d\n", filename, total_words);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    process_file(argv[1]);
    return EXIT_SUCCESS;
}