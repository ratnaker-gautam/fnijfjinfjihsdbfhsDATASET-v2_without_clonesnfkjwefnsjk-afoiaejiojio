//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define BUFFER_SIZE 1024  // Maximum size for a line buffer
#define TRUE 1
#define FALSE 0

// Function declarations
int is_whitespace(char c);
void count_words_lines_chars(FILE *file, long *word_count, long *line_count, long *char_count);

int main(int argc, char *argv[]) {
    FILE *file;
    long word_count = 0, line_count = 0, char_count = 0;

    // Check for command line arguments
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the file for reading
    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Unable to open file");
        return 1;
    }

    // Count the words, lines, and characters
    count_words_lines_chars(file, &word_count, &line_count, &char_count);

    // Close the file
    fclose(file);

    // Print the results
    printf("File: %s\n", argv[1]);
    printf("Words: %ld\n", word_count);
    printf("Lines: %ld\n", line_count);
    printf("Characters: %ld\n", char_count);

    return 0;
}

// Function to check if a character is whitespace
int is_whitespace(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

// Function to count words, lines, and characters in a file
void count_words_lines_chars(FILE *file, long *word_count, long *line_count, long *char_count) {
    char buffer[BUFFER_SIZE];
    int in_word = FALSE;
    
    while (fgets(buffer, BUFFER_SIZE, file)) {
        (*line_count)++;  // Increment line count for each line read
        for (int i = 0; buffer[i] != '\0'; i++) {
            (*char_count)++;  // Increment character count for each character
            if (is_whitespace(buffer[i])) {
                in_word = FALSE;  // We are outside a word
            } else if (!in_word) {
                in_word = TRUE;  // We have entered a new word
                (*word_count)++;  // Increment word count
            }
        }
    }
}