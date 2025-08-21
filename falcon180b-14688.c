//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_ERROR_MSG_SIZE 256

// Function prototypes
void print_error(const char *msg);
int read_line(char *buffer, int max_size);
int count_words(char *line);

// Main function
int main(void) {
    char input_line[MAX_LINE_SIZE];
    int num_words;

    // Read input line
    if (read_line(input_line, MAX_LINE_SIZE) == -1) {
        print_error("Error reading input line");
        return 1;
    }

    // Count number of words
    num_words = count_words(input_line);

    // Print result
    printf("Input line contains %d words\n", num_words);

    return 0;
}

// Function to print error message and exit program
void print_error(const char *msg) {
    fprintf(stderr, "Error: %s\n", msg);
    exit(1);
}

// Function to read input line from user
int read_line(char *buffer, int max_size) {
    int num_bytes_read;

    // Read input line
    num_bytes_read = fread(buffer, sizeof(char), max_size, stdin);

    // Check for errors
    if (num_bytes_read == 0) {
        if (ferror(stdin)) {
            print_error("Error reading input line");
        } else {
            print_error("Input line is empty");
        }
        return -1;
    }

    // Remove newline character
    buffer[num_bytes_read - 1] = '\0';

    return 0;
}

// Function to count number of words in input line
int count_words(char *line) {
    int num_words = 0;
    char *word_start;

    // Find start of first word
    word_start = strtok(line, " ");

    // Count words
    while (word_start!= NULL) {
        num_words++;

        // Find start of next word
        word_start = strtok(NULL, " ");
    }

    return num_words;
}