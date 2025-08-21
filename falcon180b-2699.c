//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct {
    int id;
    char name[50];
    float grade;
} Record;

// Define the database
Record database[MAX_RECORDS];
int num_records = 0;

// Function to add a record to the database
void add_record(int id, char* name, float grade) {
    if (num_records >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    database[num_records].id = id;
    strcpy(database[num_records].name, name);
    database[num_records].grade = grade;

    num_records++;
}

// Function to search for a record by ID
Record* search_by_id(int id) {
    for (int i = 0; i < num_records; i++) {
        if (database[i].id == id) {
            return &database[i];
        }
    }

    return NULL;
}

// Function to search for a record by name
Record* search_by_name(char* name) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return &database[i];
        }
    }

    return NULL;
}

// Function to print all records in the database
void print_records() {
    printf("ID\tName\tGrade\n");
    for (int i = 0; i < num_records; i++) {
        printf("%d\t%s\t%.2f\n", database[i].id, database[i].name, database[i].grade);
    }
}

// Main function
int main() {
    add_record(1, "John Doe", 90.5);
    add_record(2, "Jane Smith", 85.3);
    add_record(3, "Jim Brown", 92.7);

    print_records();

    Record* record = search_by_id(2);
    if (record!= NULL) {
        printf("Record found: ID %d, Name %s, Grade %.2f\n", record->id, record->name, record->grade);
    } else {
        printf("Record not found.\n");
    }

    record = search_by_name("Jane Smith");
    if (record!= NULL) {
        printf("Record found: ID %d, Name %s, Grade %.2f\n", record->id, record->name, record->grade);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}