//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

// Function to check if a character is a whitespace
bool is_whitespace(char c) {
    return (c == ' ' || c == '\t' || c == '\n');
}

// Function to count the number of words in a given line
int count_words_in_line(const char *line) {
    int word_count = 0;
    bool in_word = false;

    for (const char *p = line; *p != '\0'; ++p) {
        if (is_whitespace(*p)) {
            if (in_word) {
                ++word_count;
                in_word = false;
            }
        } else {
            in_word = true;
        }
    }

    if (in_word) {
        ++word_count;
    }

    return word_count;
}

// Function to read the file and print the word count
void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[4096];
    int total_word_count = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        int words_in_line = count_words_in_line(line);
        total_word_count += words_in_line;
    }

    fclose(file);

    printf("Total number of words in the file: %d\n", total_word_count);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    process_file(argv[1]);

    return EXIT_SUCCESS;
}