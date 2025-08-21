//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: imaginative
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
    int size;
} Database;

typedef struct {
    int id;
    int recordIndex; // points to the index in the database
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_RECORDS];
    int size;
} Index;

void initDatabase(Database *db) {
    db->size = 0;
}

void initIndex(Index *index) {
    index->size = 0;
}

void addRecord(Database *db, Index *index, int id, const char *name) {
    if (db->size >= MAX_RECORDS) {
        printf("Database is full! Can't add more records.\n");
        return;
    }
    
    Record newRecord;
    newRecord.id = id;
    strncpy(newRecord.name, name, MAX_NAME_LENGTH);
    
    db->records[db->size] = newRecord;

    // Add to index
    index->entries[index->size].id = id;
    index->entries[index->size].recordIndex = db->size;
    index->size++;

    db->size++;
    
    printf("Record added: ID=%d, Name=%s\n", id, name);
}

int searchIndex(Index *index, int id) {
    for (int i = 0; i < index->size; i++) {
        if (index->entries[i].id == id) {
            return index->entries[i].recordIndex;
        }
    }
    return -1; // Not found
}

void displayRecord(Database *db, int index) {
    if (index >= 0 && index < db->size) {
        Record r = db->records[index];
        printf("Record found: ID=%d, Name=%s\n", r.id, r.name);
    } else {
        printf("Record not found.\n");
    }
}

void displayAllRecords(Database *db) {
    printf("All Records:\n");
    for (int i = 0; i < db->size; i++) {
        Record r = db->records[i];
        printf("ID=%d, Name=%s\n", r.id, r.name);
    }
}

void freeResources(Database *db, Index *index) {
    // No dynamic allocations in this example, but if they were,
    // we'd free them here. Just a placeholder.
}

int main() {
    Database db;
    Index index;

    initDatabase(&db);
    initIndex(&index);

    // Adding some records to the database
    addRecord(&db, &index, 1, "Alice");
    addRecord(&db, &index, 2, "Bob");
    addRecord(&db, &index, 3, "Charlie");
    
    // Display all records
    displayAllRecords(&db);

    // Searching for specific records
    int searchId = 2;
    printf("Searching for Record with ID=%d...\n", searchId);
    int recordIndex = searchIndex(&index, searchId);
    displayRecord(&db, recordIndex);
    
    // Try searching for a non-existing record
    searchId = 5;
    printf("Searching for Record with ID=%d...\n", searchId);
    recordIndex = searchIndex(&index, searchId);
    displayRecord(&db, recordIndex);
    
    // Clean up resources
    freeResources(&db, &index);
    
    return 0;
}