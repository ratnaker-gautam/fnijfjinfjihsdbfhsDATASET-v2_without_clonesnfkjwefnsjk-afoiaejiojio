//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

// Function to check if a character is part of a word
int is_word_character(char c) {
    return isalpha(c) || c == '\'' || c == '-';
}

// Function to count words in a file
int count_words_in_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    char buffer[MAX_BUFFER_SIZE];
    int word_count = 0;
    int in_word = 0; // State variable to track whether we are currently in a word

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        for (int i = 0; i < strlen(buffer); i++) {
            if (is_word_character(buffer[i])) {
                if (!in_word) {
                    word_count++;
                    in_word = 1; // We are now inside a word
                }
            } else {
                in_word = 0; // Not inside a word anymore
            }
        }
    }

    fclose(file);
    return word_count;
}

// Function to display word count result
void display_word_count(const char *filename, int count) {
    printf("The file: \"%s\" contains %d word%s.\n", filename, count, count == 1 ? "" : "s");
}

// Function to process command line arguments for file names
int process_arguments(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file1.txt> [<file2.txt> ...] \n", argv[0]);
        return -1;
    }

    for (int i = 1; i < argc; i++) {
        int word_count = count_words_in_file(argv[i]);
        if (word_count != -1) {
            display_word_count(argv[i], word_count);
        }
    }

    return 0;
}

// Main function
int main(int argc, char *argv[]) {
    int result = process_arguments(argc, argv);
    return result == -1 ? EXIT_FAILURE : EXIT_SUCCESS;
}