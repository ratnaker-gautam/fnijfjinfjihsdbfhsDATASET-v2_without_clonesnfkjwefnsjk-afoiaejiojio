//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_RECORDS 1000
#define RECORD_SIZE 50

// Structure to hold a single record
typedef struct {
    char name[50];
    int age;
} record_t;

// Array to store the records
record_t records[MAX_RECORDS];

// Function to insert a record
void insert_record(record_t *record) {
    // Check if the record exists already
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(records[i].name, record->name) == 0) {
            printf("Record already exists\n");
            return;
        }
    }

    // If the record does not exist, insert it
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].name[0] == '\0') {
            memcpy(records[i].name, record->name, 50);
            records[i].age = record->age;
            break;
        }
    }
}

// Function to search for a record
record_t *search_record(char *name) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(records[i].name, name) == 0) {
            return &records[i];
        }
    }

    return NULL;
}

// Function to delete a record
void delete_record(char *name) {
    record_t *record = search_record(name);
    if (record != NULL) {
        for (int i = 0; i < MAX_RECORDS; i++) {
            if (records[i].name[0] == '\0') {
                records[i] = *record;
                break;
            }
        }
        free(record);
    }
}

int main() {
    // Insert some records
    record_t record1 = {"Alice", 25};
    record_t record2 = {"Bob", 30};
    record_t record3 = {"Charlie", 35};
    insert_record(&record1);
    insert_record(&record2);
    insert_record(&record3);

    // Search for a record
    record_t *found_record = search_record("Alice");
    if (found_record != NULL) {
        printf("Found record: %s %d\n", found_record->name, found_record->age);
    } else {
        printf("Record not found\n");
    }

    // Delete a record
    delete_record("Bob");

    // Print all the records
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].name[0] != '\0') {
            printf("%d. %s %d\n", i + 1, records[i].name, records[i].age);
        }
    }

    return 0;
}