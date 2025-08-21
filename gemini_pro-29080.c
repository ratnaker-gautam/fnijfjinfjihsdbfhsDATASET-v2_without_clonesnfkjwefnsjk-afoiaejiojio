//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of columns in the CSV file
#define MAX_COLUMNS 10

// Define the maximum length of a line in the CSV file
#define MAX_LINE_LENGTH 1024

// Define the delimiter used in the CSV file
#define DELIMITER ','

// Define the structure of a CSV record
typedef struct {
    char *columns[MAX_COLUMNS];
    int num_columns;
} CSVRecord;

// Function to read a line from a CSV file
char *read_line(FILE *fp) {
    char *line = malloc(MAX_LINE_LENGTH);
    if (line == NULL) {
        return NULL;
    }

    if (fgets(line, MAX_LINE_LENGTH, fp) == NULL) {
        free(line);
        return NULL;
    }

    // Remove the newline character from the end of the line
    line[strlen(line) - 1] = '\0';

    return line;
}

// Function to parse a CSV line into a record
CSVRecord *parse_line(char *line) {
    CSVRecord *record = malloc(sizeof(CSVRecord));
    if (record == NULL) {
        return NULL;
    }

    // Initialize the record
    record->num_columns = 0;

    // Split the line into columns
    char *token = strtok(line, DELIMITER);
    while (token != NULL) {
        record->columns[record->num_columns] = strdup(token);
        record->num_columns++;

        token = strtok(NULL, DELIMITER);
    }

    return record;
}

// Function to print a CSV record
void print_record(CSVRecord *record) {
    for (int i = 0; i < record->num_columns; i++) {
        printf("%s", record->columns[i]);

        if (i < record->num_columns - 1) {
            printf(",");
        }
    }

    printf("\n");
}

// Function to free the memory allocated for a CSV record
void free_record(CSVRecord *record) {
    for (int i = 0; i < record->num_columns; i++) {
        free(record->columns[i]);
    }

    free(record);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if a filename was provided
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the CSV file
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Read the first line of the CSV file
    char *line = read_line(fp);
    if (line == NULL) {
        perror("Error reading line");
        fclose(fp);
        return 1;
    }

    // Parse the first line of the CSV file into a record
    CSVRecord *record = parse_line(line);
    if (record == NULL) {
        perror("Error parsing line");
        fclose(fp);
        return 1;
    }

    // Print the header record
    print_record(record);

    // Free the memory allocated for the header record
    free_record(record);

    // Read the rest of the lines in the CSV file
    while ((line = read_line(fp)) != NULL) {
        // Parse the line into a record
        record = parse_line(line);
        if (record == NULL) {
            perror("Error parsing line");
            fclose(fp);
            return 1;
        }

        // Print the record
        print_record(record);

        // Free the memory allocated for the record
        free_record(record);
    }

    // Close the CSV file
    fclose(fp);

    return 0;
}