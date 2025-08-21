//Falcon-180B DATASET v1.0 Category: Database querying ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// define the maximum number of records in the database
#define MAX_RECORDS 100

// define the structure of each record in the database
typedef struct {
    char name[50];
    int age;
    char address[100];
} record;

// define the database as an array of records
record database[MAX_RECORDS];

// define the number of records currently in the database
int num_records = 0;

// function to add a new record to the database
void add_record(char* name, int age, char* address) {
    if (num_records < MAX_RECORDS) {
        strcpy(database[num_records].name, name);
        database[num_records].age = age;
        strcpy(database[num_records].address, address);
        num_records++;
    } else {
        printf("Error: database is full.\n");
    }
}

// function to display all records in the database
void display_records() {
    if (num_records > 0) {
        printf("Name\tAge\tAddress\n");
        for (int i = 0; i < num_records; i++) {
            printf("%s\t%d\t%s\n", database[i].name, database[i].age, database[i].address);
        }
    } else {
        printf("Error: database is empty.\n");
    }
}

// function to search for a record in the database by name
int search_by_name(char* name) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// main function to test the database functions
int main() {
    add_record("John Doe", 25, "123 Main St.");
    add_record("Jane Smith", 30, "456 Elm St.");
    display_records();
    int index = search_by_name("Jane Smith");
    if (index!= -1) {
        printf("Found record for %s at index %d.\n", "Jane Smith", index);
    } else {
        printf("Record not found.\n");
    }
    return 0;
}