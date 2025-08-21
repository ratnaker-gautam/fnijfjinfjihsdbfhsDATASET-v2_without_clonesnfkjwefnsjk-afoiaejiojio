//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of columns in a CSV file
#define MAX_COLUMNS 100

// Define the maximum length of a line in a CSV file
#define MAX_LINE_LENGTH 1024

// Define the delimiter used to separate columns in a CSV file
#define DELIMITER ','

// Define the structure of a CSV record
typedef struct {
    char *columns[MAX_COLUMNS];
    int num_columns;
} csv_record;

// Define the structure of a CSV reader
typedef struct {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int line_number;
    int num_records;
    csv_record *records;
} csv_reader;

// Create a new CSV reader
csv_reader *csv_reader_new(FILE *file) {
    csv_reader *reader = malloc(sizeof(csv_reader));
    reader->file = file;
    reader->line_number = 0;
    reader->num_records = 0;
    reader->records = NULL;
    return reader;
}

// Free a CSV reader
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
char *csv_reader_next_line(csv_reader *reader) {
    if (fgets(reader->line, MAX_LINE_LENGTH, reader->file) == NULL) {
        return NULL;
    }
    reader->line_number++;
    return reader->line;
}

// Parse a CSV line into a record
csv_record csv_reader_parse_line(csv_reader *reader, char *line) {
    csv_record record;
    record.num_columns = 0;
    record.columns[record.num_columns++] = strtok(line, DELIMITER);
    while ((record.columns[record.num_columns++] = strtok(NULL, DELIMITER)) != NULL) {
        ;
    }
    return record;
}

// Read all the records from a CSV file
csv_record *csv_reader_read_all(csv_reader *reader) {
    if (reader->records != NULL) {
        return reader->records;
    }
    reader->records = malloc(sizeof(csv_record) * reader->num_records);
    for (int i = 0; i < reader->num_records; i++) {
        reader->records[i] = csv_reader_parse_line(reader, csv_reader_next_line(reader));
    }
    return reader->records;
}

// Print a CSV record
void csv_record_print(csv_record *record) {
    for (int i = 0; i < record->num_columns; i++) {
        printf("%s", record->columns[i]);
        if (i < record->num_columns - 1) {
            printf(",");
        }
    }
    printf("\n");
}

// Print all the records from a CSV file
void csv_reader_print_all(csv_reader *reader) {
    for (int i = 0; i < reader->num_records; i++) {
        csv_record_print(&reader->records[i]);
    }
}

// Main function
int main() {
    // Open a CSV file
    FILE *file = fopen("data.csv", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Create a CSV reader
    csv_reader *reader = csv_reader_new(file);

    // Read all the records from the CSV file
    csv_record *records = csv_reader_read_all(reader);

    // Print all the records from the CSV file
    csv_reader_print_all(reader);

    // Free the CSV reader
    csv_reader_free(reader);

    // Close the CSV file
    fclose(file);

    return EXIT_SUCCESS;
}