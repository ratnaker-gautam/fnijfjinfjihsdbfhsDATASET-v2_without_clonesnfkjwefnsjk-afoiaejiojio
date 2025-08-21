//Falcon-180B DATASET v1.0 Category: Database querying ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Struct to store person data
typedef struct {
    char name[MAX_LENGTH];
    int age;
    char city[MAX_LENGTH];
} Person;

// Struct to store database information
typedef struct {
    int num_records;
    Person records[MAX_LENGTH];
} Database;

// Function to initialize the database
void init_database(Database* db) {
    db->num_records = 0;
}

// Function to add a record to the database
void add_record(Database* db, char* name, int age, char* city) {
    Person record = {.name = name,.age = age,.city = city };
    db->records[db->num_records++] = record;
}

// Function to search the database by name
Person* search_by_name(Database* db, char* name) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        if (strcasecmp(db->records[i].name, name) == 0) {
            return &db->records[i];
        }
    }
    return NULL;
}

// Function to search the database by city
Person* search_by_city(Database* db, char* city) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        if (strcasecmp(db->records[i].city, city) == 0) {
            return &db->records[i];
        }
    }
    return NULL;
}

// Function to display a record
void display_record(Person* record) {
    printf("Name: %s\nAge: %d\nCity: %s\n", record->name, record->age, record->city);
}

// Function to display all records in the database
void display_all_records(Database* db) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        display_record(&db->records[i]);
    }
}

int main() {
    Database db;
    init_database(&db);

    add_record(&db, "John Smith", 30, "New York");
    add_record(&db, "Jane Doe", 25, "Los Angeles");
    add_record(&db, "Bob Johnson", 40, "Chicago");

    Person* result1 = search_by_name(&db, "John Smith");
    if (result1!= NULL) {
        display_record(result1);
    }

    Person* result2 = search_by_city(&db, "Los Angeles");
    if (result2!= NULL) {
        display_record(result2);
    }

    display_all_records(&db);

    return 0;
}