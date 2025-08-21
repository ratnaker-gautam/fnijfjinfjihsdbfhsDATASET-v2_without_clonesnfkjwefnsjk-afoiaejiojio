//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our happy CSV reader struct
typedef struct {
    FILE *file;
    char *buffer;
    size_t buffer_size;
    char delimiter;
    char quote;
    int line_number;
    int column_number;
} csv_reader;

// Create a new CSV reader
csv_reader *csv_reader_new(FILE *file, char delimiter, char quote) {
    csv_reader *reader = malloc(sizeof(csv_reader));
    reader->file = file;
    reader->buffer = NULL;
    reader->buffer_size = 0;
    reader->delimiter = delimiter;
    reader->quote = quote;
    reader->line_number = 1;
    reader->column_number = 1;
    return reader;
}

// Free a CSV reader
void csv_reader_free(csv_reader *reader) {
    if (reader->buffer != NULL) {
        free(reader->buffer);
    }
    free(reader);
}

// Read a line from a CSV file
char *csv_reader_readline(csv_reader *reader) {
    // Grow the buffer if necessary
    if (reader->buffer_size == 0) {
        reader->buffer_size = 4096;
        reader->buffer = malloc(reader->buffer_size);
    } else if (reader->buffer_size < ftell(reader->file) + 1) {
        while (reader->buffer_size < ftell(reader->file) + 1) {
            reader->buffer_size *= 2;
        }
        reader->buffer = realloc(reader->buffer, reader->buffer_size);
    }

    // Read a line from the file
    char *line = fgets(reader->buffer, reader->buffer_size, reader->file);

    // Check for errors
    if (line == NULL) {
        if (feof(reader->file)) {
            return NULL; // End of file
        } else {
            perror("fgets");
            return NULL; // Error
        }
    }

    // Increment the line number
    reader->line_number++;

    // Trim the newline character
    char *newline = strchr(line, '\n');
    if (newline != NULL) {
        *newline = '\0';
    }

    return line;
}

// Read a column from a CSV line
char *csv_reader_readcolumn(csv_reader *reader) {
    // Start with an empty column
    char *column = NULL;
    size_t column_size = 0;

    // Read until we reach the delimiter or the end of the line
    int c;
    while ((c = fgetc(reader->file)) != EOF && c != reader->delimiter && c != '\n') {
        // Check for quoting
        if (c == reader->quote) {
            // Read until we reach the next quote
            while ((c = fgetc(reader->file)) != EOF && c != reader->quote) {
                // Grow the column if necessary
                if (column_size == 0) {
                    column_size = 128;
                    column = malloc(column_size);
                } else if (column_size < strlen(column) + 1) {
                    while (column_size < strlen(column) + 1) {
                        column_size *= 2;
                    }
                    column = realloc(column, column_size);
                }

                // Append the character to the column
                column[strlen(column)] = c;
            }
        } else {
            // Grow the column if necessary
            if (column_size == 0) {
                column_size = 128;
                column = malloc(column_size);
            } else if (column_size < strlen(column) + 1) {
                while (column_size < strlen(column) + 1) {
                    column_size *= 2;
                }
                column = realloc(column, column_size);
            }

            // Append the character to the column
            column[strlen(column)] = c;
        }
    }

    // Check for errors
    if (c == EOF) {
        perror("fgetc");
        return NULL; // Error
    }

    // Increment the column number
    reader->column_number++;

    // Terminate the column
    column[strlen(column)] = '\0';

    // Return the column
    return column;
}

// Read a CSV file
int csv_reader_read(csv_reader *reader) {
    // Read lines from the file until we reach the end
    char *line;
    while ((line = csv_reader_readline(reader)) != NULL) {
        printf("Line %d:\n", reader->line_number);

        // Read columns from the line until we reach the end
        char *column;
        while ((column = csv_reader_readcolumn(reader)) != NULL) {
            printf("Column %d: %s\n", reader->column_number, column);
            free(column);
        }

        // Print a newline
        printf("\n");
    }

    return 0;
}

// Our main function
int main(int argc, char **argv) {
    // Check for the correct number of arguments
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the file
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    // Create a CSV reader
    csv_reader *reader = csv_reader_new(file, ',', '"');

    // Read the CSV file
    int result = csv_reader_read(reader);

    // Free the CSV reader
    csv_reader_free(reader);

    // Close the file
    fclose(file);

    return result;
}