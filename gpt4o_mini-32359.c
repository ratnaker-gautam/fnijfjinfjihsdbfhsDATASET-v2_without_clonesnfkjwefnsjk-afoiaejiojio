//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Structure to hold a single CSV record
typedef struct {
    char **fields;  // Dynamic array of fields
    int field_count; // Number of fields in the record
} CSVRecord;

// Function prototypes
CSVRecord* create_record(int field_count);
void free_record(CSVRecord* record);
void print_record(const CSVRecord* record);
int parse_csv_line(const char* line, CSVRecord* record);
void read_csv_file(const char* filename);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <csv_file_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char* csv_filename = argv[1];
    read_csv_file(csv_filename);

    return EXIT_SUCCESS;
}

// Function to create a new CSVRecord
CSVRecord* create_record(int field_count) {
    CSVRecord* record = (CSVRecord*)malloc(sizeof(CSVRecord));
    if (!record) {
        fprintf(stderr, "Memory allocation failed for CSVRecord\n");
        return NULL;
    }

    record->fields = (char**)malloc(field_count * sizeof(char*));
    if (!record->fields) {
        free(record);
        fprintf(stderr, "Memory allocation failed for fields\n");
        return NULL;
    }

    for (int i = 0; i < field_count; i++) {
        record->fields[i] = NULL; // Initialize pointers to NULL
    }

    record->field_count = field_count;
    return record;
}

// Function to free memory allocated for a CSVRecord
void free_record(CSVRecord* record) {
    if (record) {
        for (int i = 0; i < record->field_count; i++) {
            free(record->fields[i]); // Free each field
        }
        free(record->fields);
        free(record);
    }
}

// Function to print a CSVRecord
void print_record(const CSVRecord* record) {
    for (int i = 0; i < record->field_count; i++) {
        if (record->fields[i]) {
            printf("%s%s", record->fields[i], (i < record->field_count - 1) ? "," : "\n");
        }
    }
}

// Function to parse a single line of CSV
int parse_csv_line(const char* line, CSVRecord* record) {
    char* line_copy = strdup(line); // Duplicate line to manipulate
    if (!line_copy) {
        fprintf(stderr, "Memory allocation failed for line copy\n");
        return -1;
    }

    char* token;
    int count = 0;

    // Parse the line using strtok
    token = strtok(line_copy, ",");
    while (token && count < record->field_count) {
        record->fields[count] = strdup(token); // Store each field
        if (!record->fields[count]) {
            free(line_copy);
            return -1;
        }
        count++;
        token = strtok(NULL, ",");
    }

    free(line_copy);
    record->field_count = count; // Update the field count
    return 0;
}

// Function to read a CSV file and print its contents
void read_csv_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;

    // Read each line and parse it into records
    while (fgets(line, sizeof(line), file)) {
        line_number++;
        
        // Create a record with MAX_FIELDS fields
        CSVRecord* record = create_record(MAX_FIELDS);
        if (!record) {
            fclose(file);
            return;
        }

        // Parse line to fill the record
        if (parse_csv_line(line, record) == 0) {
            printf("Record %d: ", line_number);
            print_record(record);
        } else {
            fprintf(stderr, "Error parsing line %d\n", line_number);
        }

        // Free the record
        free_record(record);
    }

    fclose(file);
}