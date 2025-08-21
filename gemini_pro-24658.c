//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 10

struct csv_reader {
    FILE *fp;
    char *line_buffer;
    size_t line_buffer_size;
    char **fields;
    size_t num_fields;
};

struct csv_reader *csv_reader_new(FILE *fp) {
    struct csv_reader *reader = malloc(sizeof(struct csv_reader));
    if (!reader) {
        return NULL;
    }

    reader->fp = fp;
    reader->line_buffer = NULL;
    reader->line_buffer_size = 0;
    reader->fields = NULL;
    reader->num_fields = 0;

    return reader;
}

void csv_reader_free(struct csv_reader *reader) {
    if (!reader) {
        return;
    }

    if (reader->line_buffer) {
        free(reader->line_buffer);
    }

    if (reader->fields) {
        for (size_t i = 0; i < reader->num_fields; i++) {
            if (reader->fields[i]) {
                free(reader->fields[i]);
            }
        }
        free(reader->fields);
    }

    free(reader);
}

int csv_reader_read_line(struct csv_reader *reader) {
    if (!reader) {
        return -1;
    }

    if (reader->line_buffer == NULL) {
        reader->line_buffer = malloc(MAX_LINE_LENGTH);
        if (!reader->line_buffer) {
            return -1;
        }
        reader->line_buffer_size = MAX_LINE_LENGTH;
    }

    // Read a line from the file
    char *line = fgets(reader->line_buffer, reader->line_buffer_size, reader->fp);
    if (!line) {
        return -1;
    }

    // Remove the newline character from the end of the line
    size_t line_length = strlen(line);
    if (line_length > 0 && line[line_length - 1] == '\n') {
        line[line_length - 1] = '\0';
    }

    return 0;
}

int csv_reader_parse_line(struct csv_reader *reader) {
    if (!reader) {
        return -1;
    }

    if (reader->fields == NULL) {
        reader->fields = malloc(sizeof(char *) * MAX_NUM_FIELDS);
        if (!reader->fields) {
            return -1;
        }
        for (size_t i = 0; i < MAX_NUM_FIELDS; i++) {
            reader->fields[i] = NULL;
        }
    }

    // Reset the number of fields
    reader->num_fields = 0;

    // Parse the line into fields using commas as delimiters
    char *field = strtok(reader->line_buffer, ",");
    while (field && reader->num_fields < MAX_NUM_FIELDS) {
        // Allocate memory for the field
        reader->fields[reader->num_fields] = malloc(strlen(field) + 1);
        if (!reader->fields[reader->num_fields]) {
            return -1;
        }

        // Copy the field into the array
        strcpy(reader->fields[reader->num_fields], field);

        // Increment the number of fields
        reader->num_fields++;

        // Get the next field
        field = strtok(NULL, ",");
    }

    return 0;
}

int main(void) {
    // Open the CSV file
    FILE *fp = fopen("data.csv", "r");
    if (!fp) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Create a CSV reader
    struct csv_reader *reader = csv_reader_new(fp);
    if (!reader) {
        perror("Error creating CSV reader");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Read and parse each line in the CSV file
    while (csv_reader_read_line(reader) == 0) {
        csv_reader_parse_line(reader);

        // Print the fields in the current line
        for (size_t i = 0; i < reader->num_fields; i++) {
            printf("%s ", reader->fields[i]);
        }
        printf("\n");
    }

    // Free the CSV reader
    csv_reader_free(reader);

    // Close the CSV file
    fclose(fp);

    return EXIT_SUCCESS;
}