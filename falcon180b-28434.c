//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000

// Define the structure for each entry in the database
typedef struct {
    char name[50];
    int age;
    float salary;
} Entry;

// Define the structure for the database
typedef struct {
    Entry entries[MAX_ENTRIES];
    int num_entries;
} Database;

// Function to initialize the database
void init_database(Database* db) {
    db->num_entries = 0;
}

// Function to add an entry to the database
void add_entry(Database* db, char* name, int age, float salary) {
    if (db->num_entries >= MAX_ENTRIES) {
        printf("Error: Database is full\n");
        return;
    }
    strcpy(db->entries[db->num_entries].name, name);
    db->entries[db->num_entries].age = age;
    db->entries[db->num_entries].salary = salary;
    db->num_entries++;
}

// Function to search the database for entries matching a given name
void search_database(Database* db, char* name) {
    int i;
    for (i = 0; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].name, name) == 0) {
            printf("Name: %s\nAge: %d\nSalary: $%.2f\n", db->entries[i].name, db->entries[i].age, db->entries[i].salary);
        }
    }
}

// Function to sort the database by age
void sort_database(Database* db) {
    int i, j;
    Entry temp;
    for (i = 0; i < db->num_entries - 1; i++) {
        for (j = i + 1; j < db->num_entries; j++) {
            if (db->entries[i].age > db->entries[j].age) {
                temp = db->entries[i];
                db->entries[i] = db->entries[j];
                db->entries[j] = temp;
            }
        }
    }
}

// Function to print the entire database
void print_database(Database* db) {
    int i;
    for (i = 0; i < db->num_entries; i++) {
        printf("Name: %s\nAge: %d\nSalary: $%.2f\n", db->entries[i].name, db->entries[i].age, db->entries[i].salary);
    }
}

int main() {
    Database db;
    init_database(&db);

    // Add some entries to the database
    add_entry(&db, "Alice", 25, 50000);
    add_entry(&db, "Bob", 30, 60000);
    add_entry(&db, "Charlie", 35, 70000);

    // Print the entire database
    print_database(&db);

    // Search for an entry
    search_database(&db, "Bob");

    // Sort the database by age
    sort_database(&db);

    // Print the entire database again
    print_database(&db);

    return 0;
}