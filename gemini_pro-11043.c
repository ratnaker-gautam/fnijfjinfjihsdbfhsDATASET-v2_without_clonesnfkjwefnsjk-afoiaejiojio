//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of columns in the CSV file
#define MAX_COLUMNS 100

// Define the maximum length of a line in the CSV file
#define MAX_LINE_LENGTH 1024

// Define the delimiter used in the CSV file
#define DELIMITER ','

// Define the newline character
#define NEWLINE '\n'

// Define the structure of a CSV file record
typedef struct {
    char *columns[MAX_COLUMNS];
    int num_columns;
} csv_record;

// Define the structure of a CSV file reader
typedef struct {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int line_number;
    csv_record *records;
    int num_records;
} csv_reader;

// Create a new CSV file reader
csv_reader *csv_reader_new(FILE *file) {
    csv_reader *reader = malloc(sizeof(csv_reader));
    reader->file = file;
    reader->line_number = 0;
    reader->records = NULL;
    reader->num_records = 0;
    return reader;
}

// Free the memory allocated by a CSV file reader
void csv_reader_free(csv_reader *reader) {
    for (int i = 0; i < reader->num_records; i++) {
        for (int j = 0; j < reader->records[i].num_columns; j++) {
            free(reader->records[i].columns[j]);
        }
        free(reader->records[i].columns);
    }
    free(reader->records);
    free(reader);
}

// Read the next line from a CSV file
int csv_reader_next_line(csv_reader *reader) {
    if (fgets(reader->line, MAX_LINE_LENGTH, reader->file) == NULL) {
        return 0;
    }
    reader->line_number++;
    return 1;
}

// Parse the next line of a CSV file into a record
int csv_reader_parse_line(csv_reader *reader) {
    char *line = reader->line;
    int num_columns = 0;
    int i = 0;
    char *column = strtok(line, DELIMITER);
    while (column != NULL) {
        if (num_columns >= MAX_COLUMNS) {
            return -1;
        }
        reader->records[reader->num_records].columns[num_columns] = strdup(column);
        num_columns++;
        column = strtok(NULL, DELIMITER);
    }
    reader->records[reader->num_records].num_columns = num_columns;
    reader->num_records++;
    return 0;
}

// Read all the records from a CSV file
int csv_reader_read_all(csv_reader *reader) {
    while (csv_reader_next_line(reader)) {
        if (csv_reader_parse_line(reader) < 0) {
            return -1;
        }
    }
    return 0;
}

// Print the records from a CSV file
void csv_reader_print(csv_reader *reader) {
    for (int i = 0; i < reader->num_records; i++) {
        for (int j = 0; j < reader->records[i].num_columns; j++) {
            printf("%s", reader->records[i].columns[j]);
            if (j < reader->records[i].num_columns - 1) {
                printf("%c", DELIMITER);
            }
        }
        printf("%c", NEWLINE);
    }
}

// Main function
int main() {
    // Open the CSV file
    FILE *file = fopen("data.csv", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Create a CSV file reader
    csv_reader *reader = csv_reader_new(file);

    // Read all the records from the CSV file
    if (csv_reader_read_all(reader) < 0) {
        perror("Error reading file");
        csv_reader_free(reader);
        fclose(file);
        return EXIT_FAILURE;
    }

    // Print the records from the CSV file
    csv_reader_print(reader);

    // Free the memory allocated by the CSV file reader
    csv_reader_free(reader);

    // Close the CSV file
    fclose(file);

    return EXIT_SUCCESS;
}