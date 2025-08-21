//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 1000
#define MAX_NAME_LENGTH 255

// Structure to store a single record
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} record_t;

// Array to store all records
record_t records[MAX_RECORDS];

// Function to insert a record
void insert_record(record_t *record) {
    int i = 0;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(records[i].name, record->name) > 0) {
            break;
        }
    }
    memcpy(&records[i], record, sizeof(record_t));
}

// Function to search for a record
record_t *search_record(char *name) {
    int i = 0;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(records[i].name, name) == 0) {
            return &records[i];
        }
    }
    return NULL;
}

// Function to update a record
void update_record(record_t *record) {
    int i = 0;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(records[i].name, record->name) == 0) {
            records[i].age = record->age;
            break;
        }
    }
}

// Function to delete a record
void delete_record(char *name) {
    int i = 0;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(records[i].name, name) == 0) {
            memset(&records[i], 0, sizeof(record_t));
            break;
        }
    }
}

int main() {
    srand(time(NULL));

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
        printf("Found record: %s, age %d\n", found_record->name, found_record->age);
    } else {
        printf("Record not found\n");
    }

    // Update a record
    record_t updated_record = {"Alice", 30};
    update_record(search_record("Alice"));

    // Delete a record
    delete_record("Bob");

    return 0;
}