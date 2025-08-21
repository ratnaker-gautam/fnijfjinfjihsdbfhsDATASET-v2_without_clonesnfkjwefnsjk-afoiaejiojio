//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256

// Function declarations
void read_lines(char lines[][MAX_LINE_LENGTH], int *line_count);
void convert_to_uppercase(char lines[][MAX_LINE_LENGTH], int line_count);
void count_characters(const char lines[][MAX_LINE_LENGTH], int line_count);
void print_lines(const char lines[][MAX_LINE_LENGTH], int line_count);

// Main function
int main() {
    char lines[MAX_LINES][MAX_LINE_LENGTH];
    int line_count = 0;

    // Read lines from user input
    read_lines(lines, &line_count);

    // Convert lines to uppercase
    convert_to_uppercase(lines, line_count);

    // Count characters in the lines
    count_characters(lines, line_count);

    // Print the processed lines
    print_lines(lines, line_count);

    return 0;
}

// Function to read lines from the user
void read_lines(char lines[][MAX_LINE_LENGTH], int *line_count) {
    printf("Enter text lines (empty line to finish):\n");

    while (*line_count < MAX_LINES) {
        fgets(lines[*line_count], MAX_LINE_LENGTH, stdin);
        // Check for empty line
        if (strcmp(lines[*line_count], "\n") == 0) {
            break;
        }
        (*line_count)++;
    }
}

// Function to convert lines to uppercase
void convert_to_uppercase(char lines[][MAX_LINE_LENGTH], int line_count) {
    for (int i = 0; i < line_count; i++) {
        for (int j = 0; lines[i][j] != '\0'; j++) {
            lines[i][j] = toupper(lines[i][j]);
        }
    }
}

// Function to count total characters across all lines
void count_characters(const char lines[][MAX_LINE_LENGTH], int line_count) {
    int total_characters = 0;
    for (int i = 0; i < line_count; i++) {
        total_characters += strlen(lines[i]);
    }

    printf("\nTotal number of characters (including whitespace): %d\n", total_characters);
}

// Function to print the processed lines
void print_lines(const char lines[][MAX_LINE_LENGTH], int line_count) {
    printf("\nProcessed lines in uppercase:\n");
    for (int i = 0; i < line_count; i++) {
        printf("%s", lines[i]);
    }
}