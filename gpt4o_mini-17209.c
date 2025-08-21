//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256

// Function to read lines from a file
void read_lines_from_file(const char *filename, char lines[][MAX_LINE_LENGTH], int *line_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file for reading");
        exit(EXIT_FAILURE);
    }

    *line_count = 0;
    while (fgets(lines[*line_count], MAX_LINE_LENGTH, file) != NULL) {
        (*line_count)++;
        if (*line_count >= MAX_LINES) {
            break;
        }
    }
    fclose(file);
}

// Function to write lines to a file
void write_lines_to_file(const char *filename, char lines[][MAX_LINE_LENGTH], int line_count) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Failed to open file for writing");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < line_count; i++) {
        fprintf(file, "%s", lines[i]);
    }
    fclose(file);
}

// Function to print the lines to the console
void print_lines(char lines[][MAX_LINE_LENGTH], int line_count) {
    printf("Content of the file:\n");
    for (int i = 0; i < line_count; i++) {
        printf("%s", lines[i]);
    }
}

// Function to append a new line to the lines array
void append_line(char lines[][MAX_LINE_LENGTH], int *line_count, const char *new_line) {
    if (*line_count < MAX_LINES) {
        strncpy(lines[*line_count], new_line, MAX_LINE_LENGTH);
        lines[*line_count][MAX_LINE_LENGTH - 1] = '\0'; // Ensure null termination
        (*line_count)++;
    } else {
        printf("Cannot append new line. Maximum line limit reached.\n");
    }
}

// Function to delete a line from the lines array
void delete_line(char lines[][MAX_LINE_LENGTH], int *line_count, int line_number) {
    if (line_number < 0 || line_number >= *line_count) {
        printf("Invalid line number.\n");
        return;
    }
    
    for (int i = line_number; i < *line_count - 1; i++) {
        strncpy(lines[i], lines[i + 1], MAX_LINE_LENGTH);
    }
    (*line_count)--;
}

// Main function demonstrating file operations
int main() {
    char lines[MAX_LINES][MAX_LINE_LENGTH];
    int line_count;

    const char *filename = "demo.txt";

    // Read lines from the file
    read_lines_from_file(filename, lines, &line_count);
    print_lines(lines, line_count);

    // Append a new line
    append_line(lines, &line_count, "This is a new line added to the file.\n");
    write_lines_to_file(filename, lines, line_count);
    
    // Print updated content
    printf("\nAfter appending a new line:\n");
    print_lines(lines, line_count);
    
    // Delete the first line
    delete_line(lines, &line_count, 0);
    write_lines_to_file(filename, lines, line_count);
    
    // Print updated content after deletion
    printf("\nAfter deleting the first line:\n");
    print_lines(lines, line_count);

    return 0;
}