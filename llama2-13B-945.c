//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 5

// Structure to represent a record
typedef struct {
    char name[50];
    int age;
    float salary;
} record_t;

// Function to read a record from the database
record_t *read_record(int record_num) {
    record_t *record = malloc(sizeof(record_t));

    // Read name
    printf("Enter name: ");
    fgets(record->name, 50, stdin);

    // Read age
    printf("Enter age: ");
    scanf("%d", &record->age);

    // Read salary
    printf("Enter salary: ");
    scanf("%f", &record->salary);

    return record;
}

// Function to write a record to the database
void write_record(int record_num, record_t *record) {
    printf("Record %d: %s (%d) %f\n", record_num, record->name, record->age, record->salary);
}

// Function to display all records
void display_records() {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        printf("Record %d: %s (%d) %f\n", i, read_record(i)->name, read_record(i)->age, read_record(i)->salary);
    }
}

int main() {
    int i, j;
    record_t *records[MAX_RECORDS];

    // Initialize records array
    for (i = 0; i < MAX_RECORDS; i++) {
        records[i] = NULL;
    }

    // Read and store records
    for (i = 0; i < MAX_RECORDS; i++) {
        records[i] = read_record(i);
    }

    // Display all records
    display_records();

    // Free memory
    for (i = 0; i < MAX_RECORDS; i++) {
        if (records[i] != NULL) {
            free(records[i]);
        }
    }

    return 0;
}