//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the input string.
#define MAX_SIZE 1024

// Define the character that separates the fields in the input string.
#define DELIMETER ','

// Define the maximum number of fields in the input string.
#define MAX_FIELDS 10

// Define the structure of a record.
typedef struct {
    char name[MAX_SIZE];
    int age;
    float salary;
} Record;

// Define the function to parse the input string and store the data in a record.
int parse_record(char *input, Record *record) {
    // Initialize the record.
    memset(record, 0, sizeof(Record));

    // Split the input string into fields.
    char *fields[MAX_FIELDS];
    int num_fields = 0;
    char *field = strtok(input, DELIMETER);
    while (field != NULL && num_fields < MAX_FIELDS) {
        fields[num_fields++] = field;
        field = strtok(NULL, DELIMETER);
    }

    // Check if the number of fields is valid.
    if (num_fields != 3) {
        return -1;
    }

    // Copy the data from the fields into the record.
    strcpy(record->name, fields[0]);
    record->age = atoi(fields[1]);
    record->salary = atof(fields[2]);

    // Return 0 if the record was parsed successfully.
    return 0;
}

// Define the function to print the record.
void print_record(Record *record) {
    // Print the record.
    printf("%s, %d, %.2f\n", record->name, record->age, record->salary);
}

// Define the main function.
int main() {
    // Get the input string from the user.
    char input[MAX_SIZE];
    printf("Enter the record: ");
    fgets(input, MAX_SIZE, stdin);

    // Parse the input string and store the data in a record.
    Record record;
    int status = parse_record(input, &record);

    // Check if the record was parsed successfully.
    if (status != 0) {
        printf("Error: Invalid record.\n");
        return EXIT_FAILURE;
    }

    // Print the record.
    print_record(&record);

    // Return 0 if the program ran successfully.
    return EXIT_SUCCESS;
}