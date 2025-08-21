//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function to read a line from a CSV file
void read_line(FILE *file, char *buffer) {
    fgets(buffer, MAX_LINE_LENGTH, file);
}

// Function to parse a CSV line into fields
int parse_csv_line(char *line, char *fields[], int max_fields) {
    int field_count = 0;
    char *token = strtok(line, ",");
    while (token != NULL && field_count < max_fields) {
        fields[field_count++] = token;
        token = strtok(NULL, ",");
    }
    return field_count;
}

// Function to print the parsed CSV fields
void print_fields(char *fields[], int field_count) {
    for (int i = 0; i < field_count; i++) {
        printf("Field %d: %s\n", i + 1, fields[i]);
    }
}

int main(int argc, char *argv[]) {
    // Check for the correct number of command-line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the CSV file
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening the file: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    // Prepare to read lines from the CSV file
    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];

    // Read each line from the file
    while (1) {
        read_line(file, line);
        // Check if we reached the end of the file
        if (feof(file)) {
            break;
        }

        // Remove the newline character from line if present
        line[strcspn(line, "\n")] = 0;

        // Parse the line into fields
        int field_count = parse_csv_line(line, fields, MAX_FIELDS);
        // Print the fields
        print_fields(fields, field_count);
    }

    // Close the opened file
    fclose(file);
    return EXIT_SUCCESS;
}