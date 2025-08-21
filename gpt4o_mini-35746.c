//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_BUFFER 1024

// Function to count words in a given string
int count_words(const char *str) {
    int in_word = 0, word_count = 0;

    while (*str) {
        if (isspace(*str)) {
            in_word = 0;
        } else {
            if (in_word == 0) {
                word_count++;
                in_word = 1;
            }
        }
        str++;
    }
    return word_count;
}

// Function to process file and count words
void process_file(const char *filename) {
    FILE *file;
    char buffer[MAX_BUFFER];
    int total_words = 0;

    file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return;
    }

    while (fgets(buffer, MAX_BUFFER, file) != NULL) {
        total_words += count_words(buffer);
    }

    fclose(file);
    printf("Total words in file '%s': %d\n", filename, total_words);
}

// Function to print usage information
void print_usage(const char *program_name) {
    printf("Usage: %s <filename>\n", program_name);
    printf("Counts the number of words in the specified file.\n");
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    process_file(argv[1]);

    return EXIT_SUCCESS;
}