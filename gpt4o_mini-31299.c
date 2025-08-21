//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int size;
} Database;

void initialize_database(Database *db) {
    db->size = 0;
}

void add_entry(Database *db, int id, const char *name) {
    if (db->size < MAX_ENTRIES) {
        db->entries[db->size].id = id;
        strncpy(db->entries[db->size].name, name, NAME_LENGTH - 1);
        db->entries[db->size].name[NAME_LENGTH - 1] = '\0'; // Ensure null-termination
        db->size++;
    } else {
        printf("Database is full. Cannot add more entries.\n");
    }
}

int compare_entries(const void *a, const void *b) {
    return ((Entry *)a)->id - ((Entry *)b)->id;
}

void sort_database(Database *db) {
    qsort(db->entries, db->size, sizeof(Entry), compare_entries);
}

int binary_search(Database *db, int target_id) {
    int low = 0, high = db->size - 1;
    
    while (low <= high) {
        int mid = (low + high) / 2;
        if (db->entries[mid].id == target_id) {
            return mid; // Found
        } else if (db->entries[mid].id < target_id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    
    return -1; // Not found
}

void display_entries(Database *db) {
    printf("\nDatabase Entries:\n");
    for (int i = 0; i < db->size; i++) {
        printf("ID: %d, Name: %s\n", db->entries[i].id, db->entries[i].name);
    }
}

int main() {
    Database db;
    initialize_database(&db);
    
    // Adding some entries into the database
    add_entry(&db, 5, "Alice");
    add_entry(&db, 3, "Bob");
    add_entry(&db, 1, "Charlie");
    add_entry(&db, 4, "David");
    add_entry(&db, 2, "Eve");
    
    // Sorting the database entries by ID
    sort_database(&db);
    
    // Display the entries
    display_entries(&db);
    
    // Searching for an entry
    int id_to_find = 3;
    int index = binary_search(&db, id_to_find);
    
    if (index != -1) {
        printf("\nFound entry with ID %d: %s\n", db.entries[index].id, db.entries[index].name);
    } else {
        printf("\nNo entry found with ID %d.\n", id_to_find);
    }
    
    // Adding more entries
    add_entry(&db, 6, "Frank");
    add_entry(&db, 7, "Grace");
    
    // Re-sort and display entries after adding new ones
    sort_database(&db);
    display_entries(&db);
    
    // Search for another entry
    id_to_find = 6;
    index = binary_search(&db, id_to_find);
    
    if (index != -1) {
        printf("\nFound entry with ID %d: %s\n", db.entries[index].id, db.entries[index].name);
    } else {
        printf("\nNo entry found with ID %d.\n", id_to_find);
    }

    // Cleanup
    printf("\nCleaning up the database...\n");
    db.size = 0; // Simulate cleanup by resetting the size

    return 0;
}