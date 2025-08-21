//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store a single record
typedef struct {
    char name[50];
    int age;
} record_t;

// Array to store all records
record_t records[10];

// Function to insert a record
void insert_record(record_t* record) {
    // Generate a random index
    int index = (int)time(NULL) % 10;

    // Check if the index is valid
    if (index >= 0 && index < 10) {
        // Copy the record to the array
        memcpy(&records[index], record, sizeof(record_t));
        printf("Record inserted at index %d: %s %d\n", index, record->name, record->age);
    } else {
        printf("Error: Index out of range\n");
    }
}

// Function to retrieve all records
void retrieve_all_records() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("Record at index %d: %s %d\n", i, records[i].name, records[i].age);
    }
}

// Function to retrieve a single record by name
record_t* retrieve_record_by_name(char* name) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(records[i].name, name) == 0) {
            return &records[i];
        }
    }
    return NULL;
}

int main() {
    // Insert some records
    record_t record1 = {"Alice", 25};
    record_t record2 = {"Bob", 30};
    record_t record3 = {"Charlie", 35};
    insert_record(&record1);
    insert_record(&record2);
    insert_record(&record3);

    // Retrieve all records
    retrieve_all_records();

    // Retrieve a single record by name
    record_t* record = retrieve_record_by_name("Alice");
    if (record != NULL) {
        printf("Found record: %s %d\n", record->name, record->age);
    } else {
        printf("Record not found\n");
    }

    return 0;
}