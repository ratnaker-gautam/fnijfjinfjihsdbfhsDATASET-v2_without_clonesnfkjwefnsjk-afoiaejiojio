//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 10

struct csv_reader {
    FILE *file;
    char *line;
    size_t line_length;
    char **fields;
    size_t num_fields;
};

struct csv_reader *csv_reader_new(FILE *file) {
    struct csv_reader *reader = malloc(sizeof(struct csv_reader));
    if (reader == NULL) {
        return NULL;
    }

    reader->file = file;
    reader->line = NULL;
    reader->line_length = 0;
    reader->fields = NULL;
    reader->num_fields = 0;

    return reader;
}

void csv_reader_free(struct csv_reader *reader) {
    if (reader->line != NULL) {
        free(reader->line);
    }

    if (reader->fields != NULL) {
        for (size_t i = 0; i < reader->num_fields; i++) {
            free(reader->fields[i]);
        }
        free(reader->fields);
    }

    free(reader);
}

int csv_reader_next_line(struct csv_reader *reader) {
    if (reader->line == NULL) {
        reader->line = malloc(MAX_LINE_LENGTH);
        if (reader->line == NULL) {
            return -1;
        }
        reader->line_length = MAX_LINE_LENGTH;
    }

    char *line = fgets(reader->line, reader->line_length, reader->file);
    if (line == NULL) {
        return -1;
    }

    // Remove the newline character from the end of the line.
    size_t line_length = strlen(line);
    if (line_length > 0 && line[line_length - 1] == '\n') {
        line[line_length - 1] = '\0';
    }

    return 0;
}

int csv_reader_parse_line(struct csv_reader *reader) {
    // Split the line into fields.
    char *field = strtok(reader->line, ",");
    while (field != NULL) {
        if (reader->num_fields == MAX_NUM_FIELDS) {
            // Reallocate the fields array to make room for more fields.
            reader->fields = realloc(reader->fields, (reader->num_fields + 1) * sizeof(char *));
            if (reader->fields == NULL) {
                return -1;
            }
        }

        // Copy the field into the fields array.
        reader->fields[reader->num_fields] = strdup(field);
        if (reader->fields[reader->num_fields] == NULL) {
            return -1;
        }

        reader->num_fields++;

        // Get the next field.
        field = strtok(NULL, ",");
    }

    return 0;
}

int main() {
    // Open the CSV file.
    FILE *file = fopen("data.csv", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Create a CSV reader.
    struct csv_reader *reader = csv_reader_new(file);
    if (reader == NULL) {
        perror("Error creating CSV reader");
        fclose(file);
        return EXIT_FAILURE;
    }

    // Read the CSV file line by line.
    while (csv_reader_next_line(reader) == 0) {
        // Parse the line into fields.
        if (csv_reader_parse_line(reader) == 0) {
            // Print the fields.
            for (size_t i = 0; i < reader->num_fields; i++) {
                printf("%s\t", reader->fields[i]);
            }
            printf("\n");
        }
    }

    // Free the CSV reader.
    csv_reader_free(reader);

    // Close the CSV file.
    fclose(file);

    return EXIT_SUCCESS;
}