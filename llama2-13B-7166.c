//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 1000
#define MAX_RECORDS 50

// Structure to store a record in the database
typedef struct {
    int id;
    char name[50];
    int age;
    float salary;
} record_t;

// Function to initialize the database
void init_database() {
    record_t records[DATABASE_SIZE];
    int i;

    // Generate random records
    for (i = 0; i < DATABASE_SIZE; i++) {
        records[i].id = rand() % 100;
        sprintf(records[i].name, "Person %d", records[i].id);
        records[i].age = rand() % 50 + 20;
        records[i].salary = rand() % 10000 + 5000;
    }

    // Shuffle the records
    for (i = 0; i < DATABASE_SIZE; i++) {
        int j = rand() % DATABASE_SIZE;
        record_t temp = records[i];
        records[i] = records[j];
        records[j] = temp;
    }

    // Store the records in the database
    for (i = 0; i < DATABASE_SIZE; i++) {
        printf("%d: %s, %d, %f\n", records[i].id, records[i].name, records[i].age, records[i].salary);
    }
}

// Function to query the database
record_t* query_database(int id) {
    record_t records[DATABASE_SIZE];
    int i;

    // Search for the record with the given ID
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (records[i].id == id) {
            return &records[i];
        }
    }

    // Not found
    return NULL;
}

int main() {
    srand(time(NULL));

    // Initialize the database
    init_database();

    // Query the database
    record_t* record = query_database(42);

    // Print the record
    if (record != NULL) {
        printf("%d: %s, %d, %f\n", record->id, record->name, record->age, record->salary);
    } else {
        printf("Not found\n");
    }

    return 0;
}