//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_AGE 120

// Define a structure for each record in the database
typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} Record;

// Function to initialize an empty database
void init_database(Record* db, int size) {
    for (int i = 0; i < size; i++) {
        strcpy(db[i].name, "");
        db[i].age = 0;
    }
}

// Function to add a new record to the database
void add_record(Record* db, int size, char* name, int age) {
    for (int i = 0; i < size; i++) {
        if (strcmp(db[i].name, "") == 0) {
            strcpy(db[i].name, name);
            db[i].age = age;
            return;
        }
    }
    printf("Database is full.\n");
}

// Function to search for a record by name
int search_record(Record* db, int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(db[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to display all records in the database
void display_records(Record* db, int size) {
    printf("Name\tAge\n");
    for (int i = 0; i < size; i++) {
        if (strcmp(db[i].name, "")!= 0) {
            printf("%s\t%d\n", db[i].name, db[i].age);
        }
    }
}

int main() {
    Record db[10];
    init_database(db, 10);

    add_record(db, 10, "John", 25);
    add_record(db, 10, "Jane", 30);
    add_record(db, 10, "Bob", 40);

    display_records(db, 10);

    int index = search_record(db, 10, "Jane");
    if (index!= -1) {
        printf("Found record: %s, %d\n", db[index].name, db[index].age);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}