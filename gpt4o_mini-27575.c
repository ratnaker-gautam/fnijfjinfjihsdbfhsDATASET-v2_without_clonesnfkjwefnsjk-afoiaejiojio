//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to count words in a string
int count_words(const char *line) {
    int in_word = 0;
    int word_count = 0;

    while (*line) {
        if (isspace(*line)) {
            in_word = 0; // End of a word
        } else if (in_word == 0) {
            in_word = 1; // Start of a word
            word_count++; // Increase the word count
        }
        line++;
    }
    return word_count;
}

// Function to count characters in a string
int count_characters(const char *line) {
    return strlen(line); // Excluding the newline character
}

// Function to process input file and count words & characters
void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int total_words = 0;
    int total_characters = 0;

    while (fgets(line, sizeof(line), file)) {
        total_words += count_words(line);
        total_characters += count_characters(line);
    }

    fclose(file);

    // Display results
    printf("Total words: %d\n", total_words);
    printf("Total characters: %d\n", total_characters);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    process_file(argv[1]);
    return EXIT_SUCCESS;
}