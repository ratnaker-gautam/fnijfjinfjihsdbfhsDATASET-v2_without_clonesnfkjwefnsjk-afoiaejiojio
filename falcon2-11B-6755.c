//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a database entry
struct database_entry {
    char name[50];
    int age;
    float salary;
};

// Define the structure for a database
struct database {
    struct database_entry entries[100];
    int num_entries;
};

// Function to add a new entry to the database
void add_entry(struct database* db, const char* name, int age, float salary) {
    if (db->num_entries == 100) {
        fprintf(stderr, "Database is full, cannot add new entry.\n");
        return;
    }
    struct database_entry new_entry;
    strcpy(new_entry.name, name);
    new_entry.age = age;
    new_entry.salary = salary;
    db->entries[db->num_entries++] = new_entry;
}

// Function to print all entries in the database
void print_entries(struct database* db) {
    for (int i = 0; i < db->num_entries; i++) {
        printf("Name: %s, Age: %d, Salary: %.2f\n", db->entries[i].name, db->entries[i].age, db->entries[i].salary);
    }
}

// Function to search for an entry by name in the database
int search_by_name(struct database* db, const char* name) {
    for (int i = 0; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    // Create a new database
    struct database db;
    db.num_entries = 0;

    // Add some entries to the database
    add_entry(&db, "John Doe", 30, 50000.00);
    add_entry(&db, "Jane Smith", 25, 45000.00);
    add_entry(&db, "Bob Johnson", 35, 60000.00);

    // Print all entries in the database
    print_entries(&db);

    // Search for an entry by name
    int result = search_by_name(&db, "Bob Johnson");
    if (result >= 0) {
        printf("Found entry for name %s at index %d\n", db.entries[result].name, result);
    } else {
        printf("Entry not found\n");
    }

    return 0;
}