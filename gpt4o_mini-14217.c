//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to count words in a given line
size_t count_words(const char *line) {
    size_t count = 0;
    int in_word = 0;

    while (*line) {
        if (isspace(*line)) {
            in_word = 0; // End of a word
        } else if (!in_word) {
            in_word = 1; // Start of a new word
            count++;
        }
        line++;
    }
    return count;
}

// Function to count characters in a given line
size_t count_characters(const char *line) {
    return strlen(line);
}

// Function to process the file and count words and characters
void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    size_t total_words = 0;
    size_t total_characters = 0;

    while (fgets(line, sizeof(line), file)) {
        total_words += count_words(line);
        total_characters += count_characters(line);
    }

    fclose(file);

    // Display the counts
    printf("Total words: %zu\n", total_words);
    printf("Total characters: %zu\n", total_characters);
}

// Function to display usage information
void display_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <filename>\n", program_name);
}

// Main function
int main(int argc, char *argv[]) {
    // Check arguments count
    if (argc != 2) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    // Process the specified file
    process_file(argv[1]);

    return EXIT_SUCCESS;
}