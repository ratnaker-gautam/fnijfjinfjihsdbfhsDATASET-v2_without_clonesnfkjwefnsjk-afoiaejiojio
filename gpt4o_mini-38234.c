//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to count words in a line
int count_words(const char* line) {
    int in_word = 0;
    int word_count = 0;

    for (const char* ptr = line; *ptr != '\0'; ptr++) {
        if (isspace((unsigned char)*ptr)) {
            if (in_word) {
                in_word = 0;
            }
        } else {
            if (!in_word) {
                in_word = 1;
                word_count++;
            }
        }
    }
    return word_count;
}

// Function to count characters in a line
int count_characters(const char* line) {
    return strlen(line);
}

// Function to count lines in a file
int count_lines(FILE *file) {
    int line_count = 0;
    char buffer[MAX_LINE_LENGTH];

    // Read the file line by line and count
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        line_count++;
    }
    rewind(file); // Reset the file pointer to the start
    return line_count;
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    int total_words = 0;
    int total_characters = 0;
    int total_lines = count_lines(file);
    char buffer[MAX_LINE_LENGTH];

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        total_words += count_words(buffer);
        total_characters += count_characters(buffer);
    }

    fclose(file);

    // Display the results
    printf("File: %s\n", filename);
    printf("Total Lines: %d\n", total_lines);
    printf("Total Words: %d\n", total_words);
    printf("Total Characters (including newlines): %d\n", total_characters);
    
    return EXIT_SUCCESS;
}