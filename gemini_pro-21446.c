//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a CSV reader
typedef struct {
    FILE *fp;       // File pointer
    char *line;      // Current line
    int line_len;   // Length of current line
    int line_num;   // Current line number
    int field_count; // Number of fields in current line
    char **fields;    // Array of field pointers
} CSVReader;

// Create a new CSV reader
CSVReader *csv_reader_new(FILE *fp) {
    CSVReader *reader = malloc(sizeof(CSVReader));
    reader->fp = fp;
    reader->line = NULL;
    reader->line_len = 0;
    reader->line_num = 0;
    reader->field_count = 0;
    reader->fields = NULL;
    return reader;
}

// Free a CSV reader
void csv_reader_free(CSVReader *reader) {
    if (reader->line) {
        free(reader->line);
    }
    if (reader->fields) {
        for (int i = 0; i < reader->field_count; i++) {
            free(reader->fields[i]);
        }
        free(reader->fields);
    }
    free(reader);
}

// Read the next line from a CSV file
int csv_reader_next_line(CSVReader *reader) {
    // Get the length of the line
    reader->line_len = getline(&reader->line, &reader->line_len, reader->fp);

    // Check for errors
    if (reader->line_len == -1) {
        return -1;
    }

    // Increment the line number
    reader->line_num++;

    // Split the line into fields
    reader->field_count = 0;
    char *field = strtok(reader->line, ",");
    while (field) {
        reader->field_count++;
        reader->fields = realloc(reader->fields, reader->field_count * sizeof(char *));
        reader->fields[reader->field_count - 1] = strdup(field);
        field = strtok(NULL, ",");
    }

    return reader->field_count;
}

// Get the value of a field at a given index
const char *csv_reader_get_field(CSVReader *reader, int index) {
    if (index < 0 || index >= reader->field_count) {
        return NULL;
    }
    return reader->fields[index];
}

// Print a CSV file
void csv_reader_print(CSVReader *reader) {
    for (int i = 0; i < reader->line_num; i++) {
        for (int j = 0; j < reader->field_count; j++) {
            printf("%s", csv_reader_get_field(reader, j));
            if (j < reader->field_count - 1) {
                printf(",");
            }
        }
        printf("\n");
    }
}

int main() {
    // Open the CSV file
    FILE *fp = fopen("test.csv", "r");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Create a CSV reader
    CSVReader *reader = csv_reader_new(fp);

    // Read the CSV file
    while (csv_reader_next_line(reader) != -1) {
        // Print the current line
        csv_reader_print(reader);
    }

    // Free the CSV reader
    csv_reader_free(reader);

    // Close the CSV file
    fclose(fp);

    return EXIT_SUCCESS;
}