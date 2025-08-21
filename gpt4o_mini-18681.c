//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Database;

typedef struct {
    int id;
    int recordIndex; // Index in the main records array
} IndexEntry;

typedef struct {
    IndexEntry indexEntries[MAX_RECORDS];
    int count;
} Index;

// Function declarations
void initDatabase(Database *db);
void addRecord(Database *db, int id, const char *name);
void createIndex(Database *db, Index *index);
int searchIndex(Index *index, int id);
void printDatabase(Database *db);
void printIndex(Index *index);

int main() {
    Database db;
    Index index;

    initDatabase(&db);
    
    // Adding records
    addRecord(&db, 1, "Alice");
    addRecord(&db, 2, "Bob");
    addRecord(&db, 3, "Charlie");
    addRecord(&db, 4, "David");
    addRecord(&db, 5, "Eve");

    printf("Database Records:\n");
    printDatabase(&db);

    // Create index based on IDs
    createIndex(&db, &index);
    printf("\nIndex Entries:\n");
    printIndex(&index);

    // Searching for records in the index
    int searchId = 3;
    int foundIndex = searchIndex(&index, searchId);

    if(foundIndex != -1) {
        printf("\nRecord found with ID %d: %s\n\n", searchId, db.records[foundIndex].name);
    } else {
        printf("\nRecord with ID %d not found!\n", searchId);
    }

    return 0;
}

// Function Definitions
void initDatabase(Database *db) {
    db->count = 0;
}

void addRecord(Database *db, int id, const char *name) {
    if (db->count < MAX_RECORDS) {
        db->records[db->count].id = id;
        strncpy(db->records[db->count].name, name, MAX_NAME_LENGTH);
        db->count++;
    } else {
        fprintf(stderr, "Database is full!\n");
    }
}

void createIndex(Database *db, Index *index) {
    index->count = 0;
    for (int i = 0; i < db->count; i++) {
        index->indexEntries[index->count].id = db->records[i].id;
        index->indexEntries[index->count].recordIndex = i;
        index->count++;
    }
}

int searchIndex(Index *index, int id) {
    for (int i = 0; i < index->count; i++) {
        if (index->indexEntries[i].id == id) {
            return index->indexEntries[i].recordIndex;
        }
    }
    return -1; // Not found
}

void printDatabase(Database *db) {
    for (int i = 0; i < db->count; i++) {
        printf("ID: %d, Name: %s\n", db->records[i].id, db->records[i].name);
    }
}

void printIndex(Index *index) {
    for (int i = 0; i < index->count; i++) {
        printf("Index ID: %d, Record Index: %d\n", index->indexEntries[i].id, index->indexEntries[i].recordIndex);
    }
}