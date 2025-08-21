//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// A structure to hold the details of the CSV records
typedef struct Record {
    char fields[MAX_FIELDS][MAX_LINE_LENGTH];
    int field_count;
} Record;

// Function prototypes
void initialize_record(Record *record);
void parse_csv_line(const char *line, Record *record);
void print_record(const Record *record);
void read_csv_file(const char *filename);

int main() {
    printf("Elementary, my dear Watson! I have taken on the case of the mysterious CSV file.\n");

    const char *filename = "data.csv";
    printf("Our subject of investigation is the file: %s\n", filename);
    read_csv_file(filename);

    return 0;
}

// A function to initialize a record
void initialize_record(Record *record) {
    record->field_count = 0;
    for (int i = 0; i < MAX_FIELDS; i++) {
        strcpy(record->fields[i], "");
    }
}

// A function to parse a single line of CSV and fill the record structure
void parse_csv_line(const char *line, Record *record) {
    char *token;
    char buffer[MAX_LINE_LENGTH];
    strcpy(buffer, line); // Copy line to buffer to avoid modifying the original

    token = strtok(buffer, ",");
    while (token != NULL && record->field_count < MAX_FIELDS) {
        strcpy(record->fields[record->field_count++], token);
        token = strtok(NULL, ",");
    }
}

// A function to print out the record in a human-friendly manner
void print_record(const Record *record) {
    printf("A new record has been unearthed:\n");
    for (int i = 0; i < record->field_count; i++) {
        printf("Field %d: %s\n", i + 1, record->fields[i]);
    }
    printf("------------------------------------------------\n");
}

// A function to read a CSV file and process each line
void read_csv_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Alas! The file could not be opened. Have you checked your leads?\n");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    Record record;
    initialize_record(&record);

    while (fgets(line, sizeof(line), file)) {
        // Remove trailing newline character
        line[strcspn(line, "\n")] = 0; 
        parse_csv_line(line, &record);
        print_record(&record);
        initialize_record(&record); // Prepare for the next record
    }

    fclose(file);
    printf("The investigation concludes, and the cases are closed for today.\n");
}