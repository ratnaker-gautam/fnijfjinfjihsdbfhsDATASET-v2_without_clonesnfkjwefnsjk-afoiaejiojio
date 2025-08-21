//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to count words in a line
int count_words(const char *line) {
    int in_word = 0;
    int word_count = 0;
    char c;

    for (int i = 0; line[i] != '\0'; i++) {
        c = line[i];
        if (isspace(c)) {
            in_word = 0; // End of a word
        } else if (!in_word) {
            in_word = 1; // Start of a new word
            word_count++;
        }
    }

    return word_count;
}

// Function to process a file and return total word count
int process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    int total_words = 0;

    while (fgets(line, sizeof(line), file)) {
        total_words += count_words(line);
    }

    fclose(file);
    return total_words;
}

// Function to display the word count result
void display_result(const char *filename, int total_words) {
    printf("The file '%s' contains %d words.\n", filename, total_words);
}

// Function to handle command-line arguments
void parse_arguments(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    for (int i = 1; i < argc; i++) {
        int word_count = process_file(argv[i]);
        if (word_count != -1) {
            display_result(argv[i], word_count);
        }
    }
}

int main(int argc, char *argv[]) {
    parse_arguments(argc, argv);
    return 0;
}