//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_FIELD_LENGTH 100
#define FILENAME "data.csv"

// Function to read CSV data from the file
int read_csv(char data[MAX_RECORDS][MAX_FIELD_LENGTH], int *numRecords) {
    FILE *file = fopen(FILENAME, "r");
    if (!file) {
        perror("File opening failed");
        return -1;
    }

    *numRecords = 0;

    while (fgets(data[*numRecords], MAX_FIELD_LENGTH, file) && *numRecords < MAX_RECORDS) {
        // Remove the newline character
        data[*numRecords][strcspn(data[*numRecords], "\n")] = 0;
        (*numRecords)++;
    }

    fclose(file);
    return 0;
}

// Function to extract fields from a CSV record
void parse_record(const char *record, char fields[][MAX_FIELD_LENGTH], int *numFields) {
    char *token;
    char recordCopy[MAX_FIELD_LENGTH];
    strcpy(recordCopy, record);

    *numFields = 0;
    token = strtok(recordCopy, ",");
    while (token != NULL && *numFields < MAX_FIELD_LENGTH) {
        strcpy(fields[*numFields], token);
        (*numFields)++;
        token = strtok(NULL, ",");
    }
}

// Function to find the average of numeric values in a specified field
double find_average(char records[MAX_RECORDS][MAX_FIELD_LENGTH], int numRecords, int fieldIndex) {
    double sum = 0.0;
    int count = 0;

    char fields[MAX_FIELD_LENGTH][MAX_FIELD_LENGTH];
    int numFields;

    for (int i = 0; i < numRecords; i++) {
        parse_record(records[i], fields, &numFields);
        if (numFields > fieldIndex) {
            sum += atof(fields[fieldIndex]);
            count++;
        }
    }
    return count ? sum / count : 0.0;
}

// Function to display records
void display_records(char records[MAX_RECORDS][MAX_FIELD_LENGTH], int numRecords) {
    for (int i = 0; i < numRecords; i++) {
        printf("%s\n", records[i]);
    }
}

// Main function to run the data mining example
int main() {
    char records[MAX_RECORDS][MAX_FIELD_LENGTH];
    int numRecords;

    // Read data from CSV file
    if (read_csv(records, &numRecords) != 0) {
        return EXIT_FAILURE;
    }

    // Display all records
    printf("Displaying all records:\n");
    display_records(records, numRecords);
    
    // Assuming the numerical value is in the second field
    double average = find_average(records, numRecords, 1);
    printf("Average of the second field: %.2f\n", average);
    
    return EXIT_SUCCESS;
}