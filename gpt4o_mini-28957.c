//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100

// Function to check if a character is a delimiter
int is_delimiter(char ch) {
    return (ch == ' ' || ch == '\n' || ch == '\t' || ch == '.' || 
            ch == ',' || ch == '!' || ch == '?' || ch == '"' || 
            ch == '\'' || ch == ';' || ch == ':' || ch == '-' || 
            ch == '(' || ch == ')' || ch == '{' || ch == '}' || 
            ch == '[' || ch == ']');
}

// Function to count words in a line
int count_words(const char *line) {
    int word_count = 0;
    int in_word = 0;
    const char *ptr = line;

    while (*ptr) {
        if (is_delimiter(*ptr)) {
            if (in_word) {
                word_count++;
                in_word = 0;
            }
        } else {
            in_word = 1;
        }
        ptr++;
    }

    if (in_word) {
        word_count++;  // Count the last word if line didn't end with a delimiter
    }

    return word_count;
}

// Main function to read file and count words
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    int total_word_count = 0;

    // Read each line and count words
    while (fgets(line, sizeof(line), file)) {
        total_word_count += count_words(line);
    }

    fclose(file);  // Close the file after reading

    // Output the total word count
    printf("Total word count: %d\n", total_word_count);

    return EXIT_SUCCESS;
}