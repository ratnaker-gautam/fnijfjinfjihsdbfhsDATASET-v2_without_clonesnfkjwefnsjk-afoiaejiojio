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
    int recordIndex;
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_RECORDS];
    int count;
} Index;

// Function to initialize the database
void initializeDatabase(Database *db) {
    db->count = 0;
}

// Function to add a record to the database
void addRecord(Database *db, int id, const char *name) {
    if (db->count < MAX_RECORDS) {
        db->records[db->count].id = id;
        strncpy(db->records[db->count].name, name, MAX_NAME_LENGTH);
        db->count++;
    } else {
        printf("Database is full. Cannot add more records.\n");
    }
}

// Function to create an index
void createIndex(Database *db, Index *index) {
    index->count = 0;
    for (int i = 0; i < db->count; i++) {
        index->entries[index->count].id = db->records[i].id;
        index->entries[index->count].recordIndex = i;
        index->count++;
    }
    for (int i = 0; i < index->count - 1; i++) {
        for (int j = i + 1; j < index->count; j++) {
            if (index->entries[i].id > index->entries[j].id) {
                IndexEntry temp = index->entries[i];
                index->entries[i] = index->entries[j];
                index->entries[j] = temp;
            }
        }
    }
}

// Function to search a record by ID using the index
Record* searchById(Index *index, Database *db, int id) {
    for (int i = 0; i < index->count; i++) {
        if (index->entries[i].id == id) {
            return &db->records[index->entries[i].recordIndex];
        }
    }
    return NULL;
}

// Function to display a record
void displayRecord(Record *record) {
    if (record != NULL) {
        printf("Record found: ID = %d, Name = %s\n", record->id, record->name);
    } else {
        printf("Record not found.\n");
    }
}

// Main function
int main() {
    Database db;
    initializeDatabase(&db);
    
    addRecord(&db, 1, "Alice");
    addRecord(&db, 2, "Bob");
    addRecord(&db, 3, "Charlie");
    
    Index index;
    createIndex(&db, &index);
    
    int searchId;
    printf("Enter the ID to search for: ");
    scanf("%d", &searchId);
    
    Record *result = searchById(&index, &db, searchId);
    displayRecord(result);
    
    // We can also display all records to see the current state of the database
    printf("\nAll Records in Database:\n");
    for (int i = 0; i < db.count; i++) {
        displayRecord(&db.records[i]);
    }
    
    return 0;
}