//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of columns in the CSV file
#define MAX_COLUMNS 10

// Define the maximum length of a line in the CSV file
#define MAX_LINE_LENGTH 1024

// Define the delimiter used to separate columns in the CSV file
#define DELIMITER ','

// Define the structure of a row in the CSV file
typedef struct {
    char *columns[MAX_COLUMNS];
    int num_columns;
} row_t;

// Define the structure of the CSV reader
typedef struct {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int line_number;
    int num_rows;
    row_t *rows;
} csv_reader_t;

// Create a new CSV reader
csv_reader_t *csv_reader_new(FILE *file) {
    csv_reader_t *reader = malloc(sizeof(csv_reader_t));
    if (reader == NULL) {
        return NULL;
    }

    reader->file = file;
    reader->line_number = 0;
    reader->num_rows = 0;
    reader->rows = NULL;

    return reader;
}

// Free the memory allocated by the CSV reader
void csv_reader_free(csv_reader_t *reader) {
    for (int i = 0; i < reader->num_rows; i++) {
        for (int j = 0; j < reader->rows[i].num_columns; j++) {
            free(reader->rows[i].columns[j]);
        }
        free(reader->rows[i].columns);
    }
    free(reader->rows);
    free(reader);
}

// Read the next line from the CSV file
int csv_reader_next_line(csv_reader_t *reader) {
    if (fgets(reader->line, MAX_LINE_LENGTH, reader->file) == NULL) {
        return 0;
    }

    reader->line_number++;

    return 1;
}

// Parse the next line of the CSV file into a row
row_t *csv_reader_parse_line(csv_reader_t *reader) {
    // Allocate memory for the row
    row_t *row = malloc(sizeof(row_t));
    if (row == NULL) {
        return NULL;
    }

    // Initialize the row
    row->num_columns = 0;
    for (int i = 0; i < MAX_COLUMNS; i++) {
        row->columns[i] = NULL;
    }

    // Parse the line
    char *token = strtok(reader->line, DELIMITER);
    while (token != NULL) {
        // Allocate memory for the column
        row->columns[row->num_columns] = malloc(strlen(token) + 1);
        if (row->columns[row->num_columns] == NULL) {
            for (int i = 0; i < row->num_columns; i++) {
                free(row->columns[i]);
            }
            free(row);
            return NULL;
        }

        // Copy the column into the row
        strcpy(row->columns[row->num_columns], token);

        // Increment the number of columns
        row->num_columns++;

        // Get the next token
        token = strtok(NULL, DELIMITER);
    }

    return row;
}

// Read the entire CSV file into memory
int csv_reader_read_all(csv_reader_t *reader) {
    // Read the first line of the CSV file
    if (!csv_reader_next_line(reader)) {
        return 0;
    }

    // Parse the first line of the CSV file
    row_t *row = csv_reader_parse_line(reader);
    if (row == NULL) {
        return 0;
    }

    // Allocate memory for the rows
    reader->rows = malloc(sizeof(row_t) * reader->num_rows);
    if (reader->rows == NULL) {
        csv_reader_free(reader);
        return 0;
    }

    // Copy the first row into the rows array
    memcpy(&reader->rows[0], row, sizeof(row_t));

    // Free the memory allocated for the first row
    csv_reader_free_row(row);

    // Read the remaining lines of the CSV file
    while (csv_reader_next_line(reader)) {
        // Parse the next line of the CSV file
        row = csv_reader_parse_line(reader);
        if (row == NULL) {
            csv_reader_free(reader);
            return 0;
        }

        // Copy the next row into the rows array
        memcpy(&reader->rows[reader->num_rows], row, sizeof(row_t));

        // Free the memory allocated for the next row
        csv_reader_free_row(row);

        // Increment the number of rows
        reader->num_rows++;
    }

    return 1;
}

// Free the memory allocated for a row
void csv_reader_free_row(row_t *row) {
    for (int i = 0; i < row->num_columns; i++) {
        free(row->columns[i]);
    }
    free(row->columns);
    free(row);
}

// Print the CSV file to the console
void csv_reader_print(csv_reader_t *reader) {
    for (int i = 0; i < reader->num_rows; i++) {
        for (int j = 0; j < reader->rows[i].num_columns; j++) {
            printf("%s", reader->rows[i].columns[j]);
            if (j < reader->rows[i].num_columns - 1) {
                printf(",");
            }
        }
        printf("\n");
    }
}

// Get the value of a cell in the CSV file
char *csv_reader_get_cell(csv_reader_t *reader, int row, int column) {
    if (row < 0 || row >= reader->num_rows) {
        return NULL;
    }

    if (column < 0 || column >= reader->rows[row].num_columns) {
        return NULL;
    }

    return reader->rows[row].columns[column];
}

// Get the number of rows in the CSV file
int csv_reader_get_num_rows(csv_reader_t *reader) {
    return reader->num_rows;
}

// Get the number of columns in the CSV file
int csv_reader_get_num_columns(csv_reader_t *reader) {
    return reader->rows[0].num_columns;
}

// Main function
int main() {
    // Open the CSV file
    FILE *file = fopen("data.csv", "r");
    if (file == NULL) {
        return EXIT_FAILURE;
    }

    // Create a new CSV reader
    csv_reader_t *reader = csv_reader_new(file);
    if (reader == NULL) {
        fclose(file);
        return EXIT_FAILURE;
    }

    // Read the entire CSV file into memory
    if (!csv_reader_read_all(reader)) {
        csv_reader_free(reader);
        fclose(file);
        return EXIT_FAILURE;
    }

    // Print the CSV file to the console
    csv_reader_print(reader);

    // Get the value of a cell in the CSV file
    char *cell = csv_reader_get_cell(reader, 0, 0);
    if (cell == NULL) {
        csv_reader_free(reader);
        fclose(file);
        return EXIT_FAILURE;
    }

    // Print the value of the cell to the console
    printf("%s\n", cell);

    // Free the memory allocated for the CSV reader
    csv_reader_free(reader);

    // Close the CSV file
    fclose(file);

    return EXIT_SUCCESS;
}