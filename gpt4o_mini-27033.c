//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to count words in a line
int count_words(const char *line) {
    int count = 0;
    int in_word = 0;

    while (*line) {
        if (isspace(*line)) {
            in_word = 0; // We've hit a space, leave the word
        } else {
            if (in_word == 0) {
                count++; // We've found a new word
                in_word = 1; // Mark as being in a word
            }
        }
        line++;
    }

    return count;
}

// Function to count characters in a line
int count_characters(const char *line) {
    return strlen(line);
}

// Function to count lines in the file
int count_lines(FILE *file) {
    int lines = 0;
    char buffer[MAX_LINE_LENGTH];

    while (fgets(buffer, sizeof(buffer), file)) {
        lines++;
    }

    rewind(file); // Reset file pointer to beginning
    return lines;
}

// Function to print the summary of the counts
void print_summary(int total_lines, int total_words, int total_characters) {
    printf("===== Summary =====\n");
    printf("Total Lines: %d\n", total_lines);
    printf("Total Words: %d\n", total_words);
    printf("Total Characters: %d\n", total_characters);
}

// Function to process the input file and count words and characters
void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_LINE_LENGTH];
    int total_words = 0;
    int total_characters = 0;

    int total_lines = count_lines(file);

    while (fgets(buffer, sizeof(buffer), file)) {
        total_words += count_words(buffer);
        total_characters += count_characters(buffer);
    }

    fclose(file);

    print_summary(total_lines, total_words, total_characters);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *filename = argv[1];
    process_file(filename);

    return 0;
}