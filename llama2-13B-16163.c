//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 5

// Structure to store a single record
typedef struct {
    char name[20];
    int age;
    float salary;
} record_t;

// Function to initialize the database
void init_db(void) {
    record_t records[MAX_RECORDS];
    int i;

    // Populate the database with some random data
    for (i = 0; i < MAX_RECORDS; i++) {
        srand(time(NULL));
        records[i].name[0] = 'A' + (rand() % 26);
        records[i].age = rand() % 100;
        records[i].salary = (float)rand() / RAND_MAX;
    }

    // Save the database to a file
    FILE *fp = fopen("database.dat", "wb");
    for (i = 0; i < MAX_RECORDS; i++) {
        fprintf(fp, "%s %d %f\n", records[i].name, records[i].age, records[i].salary);
    }
    fclose(fp);
}

// Function to retrieve a record from the database
record_t *get_record(const char *name) {
    record_t records[MAX_RECORDS];
    int i;

    // Load the database from the file
    FILE *fp = fopen("database.dat", "rb");
    for (i = 0; i < MAX_RECORDS; i++) {
        fscanf(fp, "%s %d %f\n", records[i].name, &records[i].age, &records[i].salary);
    }
    fclose(fp);

    // Find the record with the given name
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(records[i].name, name) == 0) {
            return &records[i];
        }
    }
    return NULL;
}

int main(void) {
    init_db();

    // Retrieve a record from the database
    record_t *record = get_record("Alice");

    // Print the retrieved record
    if (record != NULL) {
        printf("Name: %s, Age: %d, Salary: %f\n", record->name, record->age, record->salary);
    } else {
        printf("Record not found\n");
    }

    return 0;
}