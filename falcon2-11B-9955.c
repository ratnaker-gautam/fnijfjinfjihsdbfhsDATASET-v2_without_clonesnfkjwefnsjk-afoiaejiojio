//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Define a structure to represent an entry in the database
struct database_entry {
    char name[50];
    int age;
    double salary;
};

// Define a structure to represent a database
struct database {
    struct database_entry entries[100];
    int count;
};

// Define a function to initialize a database
void initialize_database(struct database* db) {
    db->count = 0;
    memset(db->entries, 0, sizeof(db->entries));
}

// Define a function to add an entry to the database
void add_entry(struct database* db, const char* name, int age, double salary) {
    if (db->count == 100) {
        printf("Database is full. Cannot add more entries.\n");
        return;
    }
    
    struct database_entry new_entry = {
       .name = name,
       .age = age,
       .salary = salary,
    };
    
    db->entries[db->count] = new_entry;
    db->count++;
}

// Define a function to search for an entry in the database
struct database_entry* search_entry(struct database* db, const char* name) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->entries[i].name, name) == 0) {
            return &(db->entries[i]);
        }
    }
    
    return NULL;
}

// Define a function to update an entry in the database
void update_entry(struct database* db, const char* name, int age, double salary) {
    struct database_entry* entry = search_entry(db, name);
    
    if (entry!= NULL) {
        entry->age = age;
        entry->salary = salary;
    } else {
        printf("Entry not found.\n");
    }
}

// Define a function to delete an entry from the database
void delete_entry(struct database* db, const char* name) {
    struct database_entry* entry = search_entry(db, name);
    
    if (entry!= NULL) {
        for (int i = entry - db->entries; i < db->count - 1; i++) {
            db->entries[i] = db->entries[i + 1];
        }
        
        db->count--;
    } else {
        printf("Entry not found.\n");
    }
}

int main() {
    // Initialize a database
    struct database db;
    initialize_database(&db);
    
    // Add entries to the database
    add_entry(&db, "John Doe", 30, 5000.00);
    add_entry(&db, "Jane Smith", 28, 6000.00);
    add_entry(&db, "Bob Johnson", 35, 7000.00);
    
    // Search for an entry in the database
    struct database_entry* entry = search_entry(&db, "John Doe");
    if (entry!= NULL) {
        printf("Name: %s\n", entry->name);
        printf("Age: %d\n", entry->age);
        printf("Salary: $%.2f\n", entry->salary);
    } else {
        printf("Entry not found.\n");
    }
    
    // Update an entry in the database
    update_entry(&db, "John Doe", 32, 5500.00);
    
    // Search for the updated entry in the database
    entry = search_entry(&db, "John Doe");
    if (entry!= NULL) {
        printf("Name: %s\n", entry->name);
        printf("Age: %d\n", entry->age);
        printf("Salary: $%.2f\n", entry->salary);
    } else {
        printf("Entry not found.\n");
    }
    
    // Delete an entry from the database
    delete_entry(&db, "Jane Smith");
    
    // Search for the deleted entry in the database
    entry = search_entry(&db, "Jane Smith");
    if (entry!= NULL) {
        printf("Name: %s\n", entry->name);
        printf("Age: %d\n", entry->age);
        printf("Salary: $%.2f\n", entry->salary);
    } else {
        printf("Entry not found.\n");
    }
    
    return 0;
}