//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: creative
/*
 *  Database simulation program
 *  Created by [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 5

// Structure to represent a record in the database
typedef struct {
    int id;
    char name[MAX_FIELDS];
    int age;
    char gender;
    float salary;
} Record;

// Function to print the database records
void print_records(Record records[], int num_records) {
    for (int i = 0; i < num_records; i++) {
        printf("%d. %s, %d, %c, %f\n", records[i].id, records[i].name, records[i].age, records[i].gender, records[i].salary);
    }
}

// Function to add a record to the database
void add_record(Record *records, int *num_records, char name[], int age, char gender, float salary) {
    // Check if the database is full
    if (*num_records == MAX_RECORDS) {
        printf("Database is full, cannot add more records\n");
        return;
    }

    // Add the new record
    records[*num_records].id = *num_records + 1;
    strcpy(records[*num_records].name, name);
    records[*num_records].age = age;
    records[*num_records].gender = gender;
    records[*num_records].salary = salary;

    // Increment the number of records
    *num_records += 1;
}

// Function to remove a record from the database
void remove_record(Record *records, int *num_records, int id) {
    // Check if the record exists
    if (id > *num_records || id < 1) {
        printf("Record with ID %d does not exist\n", id);
        return;
    }

    // Remove the record
    for (int i = id - 1; i < *num_records - 1; i++) {
        records[i] = records[i + 1];
    }

    // Decrement the number of records
    *num_records -= 1;
}

// Function to search for a record in the database
void search_record(Record *records, int num_records, char name[], int age, char gender, float salary) {
    // Check if the record exists
    int found = 0;
    for (int i = 0; i < num_records; i++) {
        if (strcmp(records[i].name, name) == 0 && records[i].age == age && records[i].gender == gender && records[i].salary == salary) {
            found = 1;
            break;
        }
    }

    // Print the result
    if (found) {
        printf("Record found\n");
    } else {
        printf("Record not found\n");
    }
}

// Main function
int main() {
    // Initialize the database
    Record records[MAX_RECORDS];
    int num_records = 0;

    // Add records to the database
    add_record(records, &num_records, "John", 25, 'M', 50000.0);
    add_record(records, &num_records, "Jane", 30, 'F', 60000.0);
    add_record(records, &num_records, "Bob", 40, 'M', 70000.0);
    add_record(records, &num_records, "Alice", 35, 'F', 80000.0);

    // Print the database records
    print_records(records, num_records);

    // Remove a record from the database
    remove_record(records, &num_records, 2);

    // Print the updated database records
    print_records(records, num_records);

    // Search for a record in the database
    search_record(records, num_records, "Alice", 35, 'F', 80000.0);

    return 0;
}