//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare the max number of columns and rows in the CSV file
#define MAX_COLUMNS 10
#define MAX_ROWS 100

// Define the CSV reader struct
typedef struct {
    char *filename;
    FILE *file;
    char *line;
    char **columns;
    int num_columns;
    int num_rows;
} csv_reader;

// Initialize the CSV reader
csv_reader *csv_init(char *filename) {
    // Allocate memory for the CSV reader
    csv_reader *reader = malloc(sizeof(csv_reader));
    if (reader == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for the CSV reader.\n");
        return NULL;
    }

    // Open the CSV file
    reader->filename = filename;
    reader->file = fopen(filename, "r");
    if (reader->file == NULL) {
        fprintf(stderr, "Error: Could not open the CSV file.\n");
        free(reader);
        return NULL;
    }

    // Allocate memory for the line buffer
    reader->line = malloc(1024);
    if (reader->line == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for the line buffer.\n");
        fclose(reader->file);
        free(reader);
        return NULL;
    }

    // Set the number of columns and rows to 0
    reader->num_columns = 0;
    reader->num_rows = 0;

    // Return the CSV reader
    return reader;
}

// Free the CSV reader
void csv_free(csv_reader *reader) {
    // Free the line buffer
    free(reader->line);

    // Close the CSV file
    fclose(reader->file);

    // Free the CSV reader
    free(reader);
}

// Read a line from the CSV file
char *csv_readline(csv_reader *reader) {
    // Read a line from the CSV file
    if (fgets(reader->line, 1024, reader->file) == NULL) {
        return NULL;
    }

    // Remove the newline character
    reader->line[strlen(reader->line) - 1] = '\0';

    // Return the line
    return reader->line;
}

// Split a line into columns
void csv_splitline(csv_reader *reader) {
    // Allocate memory for the columns
    reader->columns = malloc(MAX_COLUMNS * sizeof(char *));
    if (reader->columns == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for the columns.\n");
        return;
    }

    // Split the line into columns
    char *column;
    int i = 0;
    while ((column = strtok(reader->line, ",")) != NULL) {
        reader->columns[i++] = column;
    }

    // Set the number of columns
    reader->num_columns = i;
}

// Get the value of a column
char *csv_getcolumn(csv_reader *reader, int column) {
    // Return the value of the column
    if (column < 0 || column >= reader->num_columns) {
        return NULL;
    }

    return reader->columns[column];
}

// Get the number of columns in the CSV file
int csv_numcolumns(csv_reader *reader) {
    // Return the number of columns in the CSV file
    return reader->num_columns;
}

// Get the number of rows in the CSV file
int csv_numrows(csv_reader *reader) {
    // Return the number of rows in the CSV file
    return reader->num_rows;
}

// Print the CSV file
void csv_print(csv_reader *reader) {
    // Print the CSV file
    for (int i = 0; i < reader->num_rows; i++) {
        for (int j = 0; j < reader->num_columns; j++) {
            printf("%s\t", csv_getcolumn(reader, j));
        }
        printf("\n");
    }
}

// Main function
int main(int argc, char **argv) {
    // Check if the number of arguments is correct
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Initialize the CSV reader
    csv_reader *reader = csv_init(argv[1]);
    if (reader == NULL) {
        return 1;
    }

    // Read the CSV file
    char *line;
    while ((line = csv_readline(reader)) != NULL) {
        // Split the line into columns
        csv_splitline(reader);

        // Print the line
        csv_print(reader);

        // Increment the number of rows
        reader->num_rows++;
    }

    // Free the CSV reader
    csv_free(reader);

    // Return 0
    return 0;
}