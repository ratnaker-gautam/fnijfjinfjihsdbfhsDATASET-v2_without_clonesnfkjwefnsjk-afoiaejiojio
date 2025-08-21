//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of fields in a CSV record
#define MAX_FIELDS 10

// Define the maximum length of a field in a CSV record
#define MAX_FIELD_LENGTH 100

// Define the delimiter used to separate fields in a CSV record
#define DELIMITER ','

// Define the newline character
#define NEWLINE '\n'

// Define the EOF character
#define EOF -1

// Define the structure of a CSV record
typedef struct csv_record {
    char *fields[MAX_FIELDS];
    int num_fields;
} csv_record;

// Create a new CSV record
csv_record *csv_record_new() {
    csv_record *record = malloc(sizeof(csv_record));
    if (record == NULL) {
        return NULL;
    }

    record->num_fields = 0;
    for (int i = 0; i < MAX_FIELDS; i++) {
        record->fields[i] = NULL;
    }

    return record;
}

// Free a CSV record
void csv_record_free(csv_record *record) {
    if (record == NULL) {
        return;
    }

    for (int i = 0; i < record->num_fields; i++) {
        free(record->fields[i]);
    }

    free(record);
}

// Read a CSV record from a file
csv_record *csv_record_read(FILE *file) {
    csv_record *record = csv_record_new();
    if (record == NULL) {
        return NULL;
    }

    char buffer[MAX_FIELD_LENGTH];
    int field_index = 0;

    while (1) {
        // Read a character from the file
        int c = fgetc(file);

        // Check for EOF
        if (c == EOF) {
            break;
        }

        // Check for newline
        if (c == NEWLINE) {
            record->fields[field_index] = strdup(buffer);
            if (record->fields[field_index] == NULL) {
                csv_record_free(record);
                return NULL;
            }

            field_index++;
            record->num_fields++;

            buffer[0] = '\0';

            continue;
        }

        // Check for delimiter
        if (c == DELIMITER) {
            record->fields[field_index] = strdup(buffer);
            if (record->fields[field_index] == NULL) {
                csv_record_free(record);
                return NULL;
            }

            field_index++;
            record->num_fields++;

            buffer[0] = '\0';

            continue;
        }

        // Append character to buffer
        strncat(buffer, &c, 1);
    }

    return record;
}

// Print a CSV record to a file
void csv_record_print(csv_record *record, FILE *file) {
    for (int i = 0; i < record->num_fields; i++) {
        fprintf(file, "%s", record->fields[i]);

        if (i < record->num_fields - 1) {
            fprintf(file, "%c", DELIMITER);
        }
    }

    fprintf(file, "%c", NEWLINE);
}

// Read a CSV file and print the contents to the console
int main() {
    // Open the CSV file
    FILE *file = fopen("data.csv", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the CSV file line by line
    while (1) {
        // Read a CSV record from the file
        csv_record *record = csv_record_read(file);
        if (record == NULL) {
            break;
        }

        // Print the CSV record to the console
        csv_record_print(record, stdout);

        // Free the CSV record
        csv_record_free(record);
    }

    // Close the CSV file
    fclose(file);

    return EXIT_SUCCESS;
}