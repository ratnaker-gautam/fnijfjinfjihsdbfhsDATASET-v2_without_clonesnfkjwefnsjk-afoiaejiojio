//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: futuristic
// Futuristic Database Simulation Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 50
#define MAX_DATA_LEN 1000
#define MAX_ENTRIES 100

// Structure for storing data
struct Data {
    char name[MAX_NAME_LEN];
    char data[MAX_DATA_LEN];
};

// Structure for storing database
struct Database {
    struct Data entries[MAX_ENTRIES];
    int num_entries;
};

// Function to initialize database
void init_database(struct Database *db) {
    db->num_entries = 0;
}

// Function to add data to database
void add_data(struct Database *db, char *name, char *data) {
    // Check if database is full
    if (db->num_entries == MAX_ENTRIES) {
        printf("Database is full\n");
        return;
    }
    // Copy data to database
    strcpy(db->entries[db->num_entries].name, name);
    strcpy(db->entries[db->num_entries].data, data);
    db->num_entries++;
}

// Function to search for data in database
void search_data(struct Database *db, char *name) {
    // Iterate through database
    for (int i = 0; i < db->num_entries; i++) {
        // Check if name matches
        if (strcmp(db->entries[i].name, name) == 0) {
            printf("Found data: %s\n", db->entries[i].data);
            return;
        }
    }
    // Name not found
    printf("Name not found\n");
}

// Function to delete data from database
void delete_data(struct Database *db, char *name) {
    // Iterate through database
    for (int i = 0; i < db->num_entries; i++) {
        // Check if name matches
        if (strcmp(db->entries[i].name, name) == 0) {
            // Shift all entries down
            for (int j = i; j < db->num_entries - 1; j++) {
                db->entries[j] = db->entries[j + 1];
            }
            // Decrement number of entries
            db->num_entries--;
            return;
        }
    }
    // Name not found
    printf("Name not found\n");
}

// Function to update data in database
void update_data(struct Database *db, char *name, char *data) {
    // Iterate through database
    for (int i = 0; i < db->num_entries; i++) {
        // Check if name matches
        if (strcmp(db->entries[i].name, name) == 0) {
            // Update data
            strcpy(db->entries[i].data, data);
            return;
        }
    }
    // Name not found
    printf("Name not found\n");
}

// Function to print database
void print_database(struct Database *db) {
    // Iterate through database
    for (int i = 0; i < db->num_entries; i++) {
        printf("%s: %s\n", db->entries[i].name, db->entries[i].data);
    }
}

int main() {
    // Initialize database
    struct Database db;
    init_database(&db);

    // Add data to database
    add_data(&db, "Name1", "Data1");
    add_data(&db, "Name2", "Data2");
    add_data(&db, "Name3", "Data3");

    // Search for data in database
    search_data(&db, "Name1");

    // Update data in database
    update_data(&db, "Name1", "New Data1");

    // Delete data from database
    delete_data(&db, "Name2");

    // Print database
    print_database(&db);

    return 0;
}