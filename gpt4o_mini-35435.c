//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024

// Function prototypes
int is_word_char(char c);
void count_words_in_line(const char *line, int *word_count, int *char_count);
void print_word_count(int total_words, int total_chars);

// Main function
int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int total_words = 0, total_chars = 0;

    // Check if file name is provided
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    // Open the file for reading
    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read each line from the file
    while (fgets(line, sizeof(line), file)) {
        int word_count = 0, char_count = 0;
        count_words_in_line(line, &word_count, &char_count);
        total_words += word_count;
        total_chars += char_count;
    }

    // Close the file
    fclose(file);
    
    // Print the results
    print_word_count(total_words, total_chars);
    
    return EXIT_SUCCESS;
}

// Function to determine if a character is part of a word
int is_word_char(char c) {
    return isalnum(c) || c == '_'; // Allow alphanumeric characters and underscores
}

// Function to count words and characters in a line
void count_words_in_line(const char *line, int *word_count, int *char_count) {
    int in_word = 0;
    const char *p = line;

    // Iterate through each character in the line
    while (*p) {
        if (is_word_char(*p)) {
            (*char_count)++;
            if (!in_word) {
                in_word = 1; // We are in a word
                (*word_count)++;
            }
        } else {
            in_word = 0; // We are not in a word
        }
        p++;
    }
}

// Function to print the total word and character count
void print_word_count(int total_words, int total_chars) {
    printf("Total Words: %d\n", total_words);
    printf("Total Characters (including spaces): %d\n", total_chars);
}