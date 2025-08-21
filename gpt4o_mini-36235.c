//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 1024

// Function to check if a character is a word separator
int is_separator(char c) {
    return isspace(c) || ispunct(c);
}

// Function to count words, lines, and characters
void count_elements(FILE *file, int *word_count, int *line_count, int *char_count) {
    char buffer[MAX_LENGTH];
    int in_word = 0;  // To track whether we are inside a word
    
    while (fgets(buffer, MAX_LENGTH, file)) {
        int line_length = 0;

        // Increment line count
        (*line_count)++;

        // Increment character count by line length
        for (int i = 0; buffer[i] != '\0'; i++) {
            (*char_count)++;
            line_length++;

            // Check for word boundaries
            if (is_separator(buffer[i])) {
                if (in_word) {
                    in_word = 0;  // End of a word
                }
            } else {
                if (!in_word) {
                    in_word = 1;  // Start of a word
                    (*word_count)++;  // Count the word
                }
            }
        }
    }
}

// Function to display the count results
void display_counts(int words, int lines, int chars) {
    printf("Word Count: %d\n", words);
    printf("Line Count: %d\n", lines);
    printf("Character Count: %d\n", chars);
}

// Main function orchestrating the count process
int main(int argc, char *argv[]) {
    // Error handling for argument counts
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    int word_count = 0;
    int line_count = 0;
    int char_count = 0;

    // Process count of words, lines and characters
    count_elements(file, &word_count, &line_count, &char_count);
    
    // Close the file after processing
    fclose(file);
    
    // Display the results
    display_counts(word_count, line_count, char_count);
    
    return EXIT_SUCCESS;
}