//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

// Function prototypes
void read_csv(const char *filename);
void parse_line(char *line);
void handle_error(const char *message);

/**
 * This is the main function responsible for driving the program.
 */
int main(int argc, char *argv[]) {
    if (argc != 2) {
        handle_error("Usage: ./csv_reader <filename>");
    }

    const char *filename = argv[1];
    read_csv(filename);

    return 0;
}

/**
 * Reads a CSV file line by line and processes each line.
 */
void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        handle_error("Error opening file.");
    }

    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        parse_line(line);
    }

    if (fclose(file) != 0) {
        handle_error("Error closing file.");
    }
}

/**
 * Parses each line of the CSV and prints the individual columns.
 */
void parse_line(char *line) {
    char *columns[MAX_COLUMNS];
    int column_count = 0;

    char *token = strtok(line, ",");
    while (token != NULL) {
        if (column_count >= MAX_COLUMNS) {
            handle_error("Error: Too many columns in line.");
        }
        columns[column_count++] = strdup(token); // Duplicate token
        token = strtok(NULL, ",");
    }

    printf("Parsed Line: ");
    for (int i = 0; i < column_count; i++) {
        if (i > 0) {
            printf(" | ");
        }
        printf("[%s]", columns[i]);
        free(columns[i]); // Avoid memory leak
    }
    printf("\n");
}

/**
 * Handles error messages and exits the program.
 */
void handle_error(const char *message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(EXIT_FAILURE);
}