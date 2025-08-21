//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the database structure
typedef struct {
    char name[50];
    int age;
    float weight;
    double height;
} person;

// Define the database array
person database[100];

// Define the number of records
int num_records = 50;

// Function to insert a record into the database
void insert_record(person *new_record) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (strcmp(new_record->name, database[i].name) < 0) {
            break;
        }
    }
    if (i == num_records) {
        printf("Record already exists\n");
        return;
    }
    strcpy(database[i].name, new_record->name);
    database[i].age = new_record->age;
    database[i].weight = new_record->weight;
    database[i].height = new_record->height;
}

// Function to search for a record in the database
person *search_record(char *name) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (strcmp(name, database[i].name) == 0) {
            return &database[i];
        }
    }
    return NULL;
}

// Function to update a record in the database
void update_record(person *record) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (strcmp(record->name, database[i].name) == 0) {
            strcpy(database[i].name, record->name);
            database[i].age = record->age;
            database[i].weight = record->weight;
            database[i].height = record->height;
            break;
        }
    }
}

// Function to delete a record from the database
void delete_record(char *name) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (strcmp(name, database[i].name) == 0) {
            // Remove the record from the database
            for (int j = i; j < num_records - 1; j++) {
                database[j] = database[j + 1];
            }
            num_records--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    // Insert some records into the database
    person new_record1 = {"Alice", 25, 50.5, 160.5};
    person new_record2 = {"Bob", 30, 70.5, 180.5};
    person new_record3 = {"Charlie", 20, 45.5, 170.5};
    insert_record(&new_record1);
    insert_record(&new_record2);
    insert_record(&new_record3);

    // Search for a record in the database
    person *found_record = search_record("Alice");
    if (found_record != NULL) {
        printf("Found record: %s (%d %f %f)\n", found_record->name, found_record->age, found_record->weight, found_record->height);
    } else {
        printf("Record not found\n");
    }

    // Update a record in the database
    person updated_record = {"Bob", 35, 75.5, 190.5};
    update_record(&updated_record);

    // Delete a record from the database
    delete_record("Alice");

    return 0;
}