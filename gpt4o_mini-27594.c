//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void count_words_in_line(const char *line, int *word_count, int *char_count, int *line_count) {
    int i = 0;
    int in_word = 0; // Boolean flag to track whether we are inside a word
    *line_count += 1; // Increase line count with each call

    while (line[i] != '\0') {
        if (isspace(line[i])) {
            // If current character is whitespace, set in_word to false
            if (in_word) {
                in_word = 0; // Leaving a word
            }
        } else {
            // If current character is not whitespace, we check if we were out of a word
            if (!in_word) {
                (*word_count)++; // We found a new word
                in_word = 1; // We're now inside a word
            }
            (*char_count)++; // Count the character
        }
        i++;
    }
}

void display_counts(int word_count, int char_count, int line_count) {
    printf("Total lines: %d\n", line_count);
    printf("Total words: %d\n", word_count);
    printf("Total characters: %d\n", char_count);
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return; // Exit if file cannot be opened
    }

    char line[MAX_LINE_LENGTH];
    int word_count = 0, char_count = 0, line_count = 0;

    while (fgets(line, sizeof(line), file)) {
        count_words_in_line(line, &word_count, &char_count, &line_count);
    }

    fclose(file); // Close the file after processing
    display_counts(word_count, char_count, line_count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE; // Ensure correct usage
    }

    const char *filename = argv[1];
    process_file(filename); // Process the given file
    return EXIT_SUCCESS; // Return success code
}