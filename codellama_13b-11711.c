//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: post-apocalyptic
// post-apocalyptic_indexing_system.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_NAME_LENGTH 50

// Structures for storing data
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char gender;
    char occupation[MAX_NAME_LENGTH];
} Person;

typedef struct {
    Person records[MAX_RECORDS];
    int num_records;
} Database;

// Function prototypes
void add_record(Database *db, Person record);
void print_database(Database *db);

int main() {
    Database db;
    db.num_records = 0;

    // Add records to the database
    Person p1 = {"John", 30, 'M', "Software Engineer"};
    add_record(&db, p1);

    Person p2 = {"Jane", 25, 'F', "Doctor"};
    add_record(&db, p2);

    Person p3 = {"Bob", 40, 'M', "Farmer"};
    add_record(&db, p3);

    // Print the database
    print_database(&db);

    return 0;
}

void add_record(Database *db, Person record) {
    // Add record to the database
    db->records[db->num_records] = record;
    db->num_records++;
}

void print_database(Database *db) {
    // Print all records in the database
    for (int i = 0; i < db->num_records; i++) {
        Person p = db->records[i];
        printf("Name: %s, Age: %d, Gender: %c, Occupation: %s\n", p.name, p.age, p.gender, p.occupation);
    }
}