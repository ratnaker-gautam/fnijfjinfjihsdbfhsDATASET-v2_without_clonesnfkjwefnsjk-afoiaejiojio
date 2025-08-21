//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATABASE_SIZE 100

// Define the structure of the database
struct database {
    char name[MAX_DATABASE_SIZE];
    int age;
    char address[MAX_DATABASE_SIZE];
};

// Function to add a new record to the database
void add_record(struct database *db, int index, char *name, int age, char *address) {
    strcpy(db[index].name, name);
    db[index].age = age;
    strcpy(db[index].address, address);
}

// Function to display a record from the database
void display_record(struct database *db, int index) {
    printf("Name: %s\nAge: %d\nAddress: %s\n", db[index].name, db[index].age, db[index].address);
}

// Function to search for a record in the database
int search_record(struct database *db, int size, char *name) {
    int i;
    for(i = 0; i < size; i++) {
        if(strcmp(db[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    struct database db[MAX_DATABASE_SIZE];
    int size = 0;

    // Add some records to the database
    add_record(db, size++, "John Smith", 25, "123 Main St.");
    add_record(db, size++, "Jane Doe", 30, "456 Elm St.");

    // Display all the records in the database
    printf("All records:\n");
    int i;
    for(i = 0; i < size; i++) {
        display_record(db, i);
    }

    // Search for a specific record
    int index = search_record(db, size, "John Smith");
    if(index!= -1) {
        printf("Record found:\n");
        display_record(db, index);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}