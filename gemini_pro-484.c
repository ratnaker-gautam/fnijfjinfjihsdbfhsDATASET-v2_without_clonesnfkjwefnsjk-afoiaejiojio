//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A simple CSV reader function.
struct csv_reader {
    FILE *fp;
    char *line;
    size_t line_len;
    size_t line_i;
};

// Open a CSV file for reading.
struct csv_reader *csv_open(const char *filename) {
    struct csv_reader *csv = malloc(sizeof(struct csv_reader));
    if (csv == NULL) {
        return NULL;
    }
    csv->fp = fopen(filename, "r");
    if (csv->fp == NULL) {
        free(csv);
        return NULL;
    }
    csv->line = NULL;
    csv->line_len = 0;
    csv->line_i = 0;
    return csv;
}

// Close a CSV file.
void csv_close(struct csv_reader *csv) {
    if (csv->fp != NULL) {
        fclose(csv->fp);
    }
    if (csv->line != NULL) {
        free(csv->line);
    }
    free(csv);
}

// Read a line from a CSV file.
char *csv_readline(struct csv_reader *csv) {
    if (csv->line == NULL) {
        csv->line = malloc(1024);
        if (csv->line == NULL) {
            return NULL;
        }
        csv->line_len = 1024;
    }
    while (1) {
        // Read a character.
        int c = fgetc(csv->fp);
        if (c == EOF) {
            // End of file.
            return NULL;
        }
        // Check if we have enough space.
        if (csv->line_i + 1 >= csv->line_len) {
            // Double the size of the line.
            csv->line = realloc(csv->line, 2 * csv->line_len);
            if (csv->line == NULL) {
                return NULL;
            }
            csv->line_len *= 2;
        }
        // Store the character.
        csv->line[csv->line_i++] = (char)c;
        // Check for a newline character.
        if (c == '\n') {
            // End of line.
            csv->line[csv->line_i] = '\0';
            return csv->line;
        }
    }
}

// Split a line into fields.
char **csv_split(char *line) {
    char **fields = malloc(sizeof(char *) * 1024);
    if (fields == NULL) {
        return NULL;
    }
    size_t nfields = 0;
    while (1) {
        // Skip leading whitespace.
        while (*line == ' ' || *line == '\t') {
            line++;
        }
        if (*line == '\0') {
            // End of line.
            break;
        }
        // Start of a new field.
        fields[nfields++] = line;
        // Skip the field.
        while (*line != ' ' && *line != '\t' && *line != '\0') {
            line++;
        }
        if (*line == '\0') {
            // End of line.
            break;
        }
        // Terminate the field.
        *line++ = '\0';
    }
    return fields;
}

// Free the fields returned by csv_split().
void csv_free_fields(char **fields) {
    free(fields);
}

// Print the fields in a line.
void csv_print_fields(char **fields) {
    size_t i;
    for (i = 0; fields[i] != NULL; i++) {
        printf("%s ", fields[i]);
    }
    printf("\n");
}

// Read and print a CSV file.
int main(int argc, char **argv) {
    struct csv_reader *csv;
    char *line;
    char **fields;

    // Open the CSV file.
    csv = csv_open("data.csv");
    if (csv == NULL) {
        fprintf(stderr, "Error opening CSV file.\n");
        return EXIT_FAILURE;
    }

    // Read and print each line of the CSV file.
    while ((line = csv_readline(csv)) != NULL) {
        // Split the line into fields.
        fields = csv_split(line);
        if (fields == NULL) {
            fprintf(stderr, "Error splitting line into fields.\n");
            return EXIT_FAILURE;
        }

        // Print the fields.
        csv_print_fields(fields);

        // Free the fields.
        csv_free_fields(fields);
    }

    // Close the CSV file.
    csv_close(csv);

    return EXIT_SUCCESS;
}