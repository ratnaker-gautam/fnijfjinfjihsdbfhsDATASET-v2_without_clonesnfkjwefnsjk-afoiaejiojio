//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_INDEX 100
#define MAX_DATA_LENGTH 256

typedef struct {
    int id;
    char data[MAX_DATA_LENGTH];
} DatabaseEntry;

typedef struct {
    int entryId;
    int indexPosition;
} IndexEntry;

typedef struct {
    IndexEntry index[MAX_INDEX];
    int totalEntries;
} IndexSystem;

DatabaseEntry database[MAX_ENTRIES];
IndexSystem indexSystem;

void initDatabase() {
    // Initialize database entries
    for (int i = 0; i < MAX_ENTRIES; i++) {
        database[i].id = -1; // -1 indicates unused
        snprintf(database[i].data, MAX_DATA_LENGTH, "Sample Data %d", i);
    }
}

void addData(int id, const char *data) {
    if (id < 0 || id >= MAX_ENTRIES || database[id].id != -1) {
        printf("Error: Invalid ID or entry already exists!\n");
        return;
    }

    database[id].id = id;
    strncpy(database[id].data, data, MAX_DATA_LENGTH);
    
    // Create an index for the new entry
    indexSystem.index[indexSystem.totalEntries].entryId = id;
    indexSystem.index[indexSystem.totalEntries].indexPosition = indexSystem.totalEntries;
    indexSystem.totalEntries++;
    
    printf("Added Entry ID: %d, Data: '%s'\n", id, data);
}

DatabaseEntry* queryDataById(int id) {
    if (id < 0 || id >= MAX_ENTRIES) {
        printf("Error: ID out of bounds!\n");
        return NULL;
    }
    if (database[id].id == -1) {
        printf("Error: No entry found for ID %d!\n", id);
        return NULL;
    }
    return &database[id];
}

void displayAllEntries() {
    printf("\n=== All Database Entries ===\n");
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (database[i].id != -1) {
            printf("ID: %d, Data: '%s'\n", database[i].id, database[i].data);
        }
    }
}

void displayAllIndexes() {
    printf("\n=== All Index Entries ===\n");
    for (int i = 0; i < indexSystem.totalEntries; i++) {
        printf("Index: Entry ID: %d, Position: %d\n", indexSystem.index[i].entryId, indexSystem.index[i].indexPosition);
    }
}

void initIndexSystem() {
    indexSystem.totalEntries = 0;
}

int main() {
    initDatabase();
    initIndexSystem();

    // Adding sample data
    addData(0, "Futuristic Data Alpha");
    addData(1, "Futuristic Data Beta");
    addData(2, "Futuristic Data Gamma");

    // Display all entries and indexes
    displayAllEntries();
    displayAllIndexes();

    // Querying an entry
    int queryId = 1;
    DatabaseEntry *entry = queryDataById(queryId);
    if (entry) {
        printf("\nQueried Entry ID: %d, Data: '%s'\n", entry->id, entry->data);
    }

    // Attempting to add a duplicate entry
    addData(1, "Another Futuristic Data Beta");

    // Adding more entries with random data
    for (int i = 3; i < 10; i++) {
        char dynamicData[MAX_DATA_LENGTH];
        snprintf(dynamicData, MAX_DATA_LENGTH, "Futuristic Data %d", i);
        addData(i, dynamicData);
    }

    // Final display
    displayAllEntries();
    displayAllIndexes();
    
    return 0;
}