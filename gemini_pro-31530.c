//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 100

// Data structures
typedef struct {
    char *fields[MAX_NUM_FIELDS];
    int num_fields;
} CSVRow;

// Function prototypes
CSVRow *read_csv_row(FILE *fp);
void free_csv_row(CSVRow *row);

// Main function
int main(int argc, char *argv[]) {
    // Check for valid arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the CSV file
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Read all the CSV rows
    CSVRow *row;
    while ((row = read_csv_row(fp)) != NULL) {
        // Print the row data
        for (int i = 0; i < row->num_fields; i++) {
            printf("%s", row->fields[i]);
            if (i < row->num_fields - 1) {
                printf(",");
            }
        }
        printf("\n");

        // Free the row data
        free_csv_row(row);
    }

    // Close the CSV file
    fclose(fp);

    return EXIT_SUCCESS;
}

// Read a single CSV row from a file
CSVRow *read_csv_row(FILE *fp) {
    // Allocate memory for the row
    CSVRow *row = malloc(sizeof(CSVRow));
    if (row == NULL) {
        perror("malloc");
        return NULL;
    }

    // Initialize the row
    row->num_fields = 0;
    for (int i = 0; i < MAX_NUM_FIELDS; i++) {
        row->fields[i] = NULL;
    }

    // Read the line
    char line[MAX_LINE_LENGTH];
    if (fgets(line, MAX_LINE_LENGTH, fp) == NULL) {
        return NULL;
    }

    // Parse the line
    char *field = strtok(line, ",");
    while (field != NULL) {
        // Unescape the field
        char *unescaped_field = malloc(strlen(field) + 1);
        if (unescaped_field == NULL) {
            perror("malloc");
            free_csv_row(row);
            return NULL;
        }
        int j = 0;
        for (int i = 0; i < strlen(field); i++) {
            if (field[i] == '"') {
                if (i + 1 < strlen(field) && field[i + 1] == '"') {
                    i++;
                } else {
                    continue;
                }
            }
            unescaped_field[j++] = field[i];
        }
        unescaped_field[j] = '\0';

        // Store the field
        row->fields[row->num_fields++] = unescaped_field;

        // Get the next field
        field = strtok(NULL, ",");
    }

    return row;
}

// Free the memory allocated for a CSV row
void free_csv_row(CSVRow *row) {
    // Free the fields
    for (int i = 0; i < row->num_fields; i++) {
        free(row->fields[i]);
    }

    // Free the row
    free(row);
}