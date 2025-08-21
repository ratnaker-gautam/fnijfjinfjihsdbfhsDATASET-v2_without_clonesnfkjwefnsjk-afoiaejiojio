//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256

// Function to count words in a given string
int count_words(const char *line) {
    int count = 0;
    int in_word = 0;
    while (*line) {
        if (isspace((unsigned char)*line)) {
            in_word = 0; // We encountered a space, so we're not in a word
        } else {
            if (in_word == 0) {
                count++; // Start of a new word
                in_word = 1; // We are now in a word
            }
        }
        line++;
    }
    return count;
}

// Function to process a line read from the input
void process_line(char *line, int *total_words) {
    int words_in_line = count_words(line);
    *total_words += words_in_line;

    // Output to the wasteland
    printf("Lines processed: %d | Words found: %d\n", 1, words_in_line);
}

// Main function - the end of the world as we know it
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Survivor! Usage: %s <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "The document of truth could not be found: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    int total_words = 0;
    int line_count = 0;

    // While the echo of the dead earth still exists in lines
    while (fgets(line, sizeof(line), file) != NULL) {
        line_count++;
        process_line(line, &total_words);
    }

    fclose(file);

    // Summary of our search in the desolate world
    printf("Survivor, you have uncovered a total of %d lines and %d words!\n", line_count, total_words);
    return EXIT_SUCCESS;
}