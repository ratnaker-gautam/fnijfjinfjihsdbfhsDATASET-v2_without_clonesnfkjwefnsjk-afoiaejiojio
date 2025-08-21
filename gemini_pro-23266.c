//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a CSV file
struct CSV {
    FILE *fp;
    char *line;
    int line_size;
    int line_number;
};

// Function to open a CSV file
struct CSV *csv_open(const char *filename) {
    struct CSV *csv = malloc(sizeof(struct CSV));
    if (!csv) {
        return NULL;
    }

    csv->fp = fopen(filename, "r");
    if (!csv->fp) {
        free(csv);
        return NULL;
    }

    csv->line = NULL;
    csv->line_size = 0;
    csv->line_number = 0;

    return csv;
}

// Function to close a CSV file
void csv_close(struct CSV *csv) {
    if (csv->fp) {
        fclose(csv->fp);
        csv->fp = NULL;
    }

    if (csv->line) {
        free(csv->line);
        csv->line = NULL;
    }

    free(csv);
}

// Function to read a line from a CSV file
char *csv_readline(struct CSV *csv) {
    if (!csv->fp) {
        return NULL;
    }

    if (!csv->line) {
        csv->line_size = 1024;
        csv->line = malloc(csv->line_size);
        if (!csv->line) {
            return NULL;
        }
    }

    while (fgets(csv->line, csv->line_size, csv->fp)) {
        csv->line_number++;

        // Check if the line is too long
        if (strlen(csv->line) == csv->line_size - 1) {
            csv->line_size *= 2;
            csv->line = realloc(csv->line, csv->line_size);
            if (!csv->line) {
                return NULL;
            }
        }

        // Check if the line is empty
        if (strlen(csv->line) == 0) {
            continue;
        }

        // Remove the newline character from the end of the line
        csv->line[strlen(csv->line) - 1] = '\0';

        return csv->line;
    }

    return NULL;
}

// Function to parse a line from a CSV file into a list of strings
char **csv_parse_line(char *line) {
    int num_fields = 0;
    char **fields = NULL;

    // Count the number of fields in the line
    for (char *p = line; *p; p++) {
        if (*p == ',') {
            num_fields++;
        }
    }

    // Allocate memory for the fields
    fields = malloc((num_fields + 1) * sizeof(char *));
    if (!fields) {
        return NULL;
    }

    // Parse the line into fields
    int i = 0;
    for (char *p = line; *p; p++) {
        if (*p == ',') {
            *p = '\0';
            fields[i++] = strdup(line);
            line = p + 1;
        }
    }
    fields[i] = strdup(line);

    return fields;
}

// Function to print a CSV file
void csv_print(struct CSV *csv) {
    if (!csv->fp) {
        return;
    }

    rewind(csv->fp);

    char *line;
    while ((line = csv_readline(csv))) {
        printf("%s\n", line);
    }
}

// Main function
int main() {
    // Open a CSV file
    struct CSV *csv = csv_open("data.csv");
    if (!csv) {
        fprintf(stderr, "Error: could not open file data.csv\n");
        return EXIT_FAILURE;
    }

    // Read the first line from the CSV file
    char *line = csv_readline(csv);
    if (!line) {
        fprintf(stderr, "Error: could not read line from file data.csv\n");
        csv_close(csv);
        return EXIT_FAILURE;
    }

    // Parse the first line into fields
    char **fields = csv_parse_line(line);
    if (!fields) {
        fprintf(stderr, "Error: could not parse line from file data.csv\n");
        csv_close(csv);
        return EXIT_FAILURE;
    }

    // Print the fields
    for (int i = 0; fields[i]; i++) {
        printf("%s\n", fields[i]);
    }

    // Free the memory allocated for the fields
    for (int i = 0; fields[i]; i++) {
        free(fields[i]);
    }
    free(fields);

    // Close the CSV file
    csv_close(csv);

    return EXIT_SUCCESS;
}