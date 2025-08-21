//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS  100

// Declaration of the CSV reader struct
typedef struct {
    char *line_buffer;
    size_t line_buffer_size;
    int num_fields;
    char *fields[MAX_NUM_FIELDS];
} csv_reader_t;

// Function to create a new CSV reader
csv_reader_t *csv_reader_new() {
    csv_reader_t *reader = malloc(sizeof(csv_reader_t));
    if (reader == NULL) {
        return NULL;
    }

    reader->line_buffer = NULL;
    reader->line_buffer_size = 0;
    reader->num_fields = 0;
    for (int i = 0; i < MAX_NUM_FIELDS; i++) {
        reader->fields[i] = NULL;
    }

    return reader;
}

// Function to free a CSV reader
void csv_reader_free(csv_reader_t *reader) {
    if (reader == NULL) {
        return;
    }

    if (reader->line_buffer != NULL) {
        free(reader->line_buffer);
    }

    for (int i = 0; i < MAX_NUM_FIELDS; i++) {
        if (reader->fields[i] != NULL) {
            free(reader->fields[i]);
        }
    }

    free(reader);
}

// Function to read the next line from a CSV file
int csv_reader_read_line(csv_reader_t *reader, FILE *fp) {
    // Check if the reader is valid
    if (reader == NULL || fp == NULL) {
        return -1;
    }

    // Reset the reader
    reader->num_fields = 0;
    for (int i = 0; i < MAX_NUM_FIELDS; i++) {
        if (reader->fields[i] != NULL) {
            free(reader->fields[i]);
        }
        reader->fields[i] = NULL;
    }

    // Read the line from the file
    char *line = NULL;
    size_t line_size = 0;
    ssize_t bytes_read = getline(&line, &line_size, fp);
    if (bytes_read == -1) {
        return -1;
    }

    // Remove the trailing newline from the line
    if (bytes_read > 0 && line[bytes_read - 1] == '\n') {
        line[bytes_read - 1] = '\0';
    }

    // Resize the reader's line buffer if necessary
    if (bytes_read > reader->line_buffer_size) {
        reader->line_buffer = realloc(reader->line_buffer, bytes_read + 1);
        if (reader->line_buffer == NULL) {
            free(line);
            return -1;
        }
        reader->line_buffer_size = bytes_read + 1;
    }

    // Copy the line into the reader's line buffer
    strcpy(reader->line_buffer, line);
    free(line);

    // Parse the line into fields
    char *field = strtok(reader->line_buffer, ",");
    while (field != NULL && reader->num_fields < MAX_NUM_FIELDS) {
        reader->fields[reader->num_fields] = strdup(field);
        if (reader->fields[reader->num_fields] == NULL) {
            return -1;
        }
        reader->num_fields++;
        field = strtok(NULL, ",");
    }

    return 0;
}

// Function to get the value of a field by index
char *csv_reader_get_field(csv_reader_t *reader, int index) {
    // Check if the reader is valid
    if (reader == NULL || index < 0 || index >= reader->num_fields) {
        return NULL;
    }

    return reader->fields[index];
}

// Function to get the number of fields in the current line
int csv_reader_get_num_fields(csv_reader_t *reader) {
    // Check if the reader is valid
    if (reader == NULL) {
        return -1;
    }

    return reader->num_fields;
}

// Function to print the current line
void csv_reader_print_line(csv_reader_t *reader) {
    // Check if the reader is valid
    if (reader == NULL) {
        return;
    }

    for (int i = 0; i < reader->num_fields; i++) {
        printf("%s", reader->fields[i]);
        if (i < reader->num_fields - 1) {
            printf(",");
        }
    }
    printf("\n");
}

int main() {
    // Create a new CSV reader
    csv_reader_t *reader = csv_reader_new();
    if (reader == NULL) {
        fprintf(stderr, "Error creating CSV reader\n");
        return EXIT_FAILURE;
    }

    // Open the CSV file
    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening CSV file\n");
        csv_reader_free(reader);
        return EXIT_FAILURE;
    }

    // Read the CSV file line by line
    while (csv_reader_read_line(reader, fp) == 0) {
        // Print the current line
        csv_reader_print_line(reader);
    }

    // Close the CSV file
    fclose(fp);

    // Free the CSV reader
    csv_reader_free(reader);

    return EXIT_SUCCESS;
}