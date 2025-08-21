//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50
#define EMAIL_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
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
    IndexEntry index[MAX_RECORDS];
    int count;
} Index;

// Function to initialize the database
void initDatabase(Database *db) {
    db->count = 0;
}

// Function to add records to the database
void addRecord(Database *db, int id, const char *name, const char *email) {
    if (db->count < MAX_RECORDS) {
        db->records[db->count].id = id;
        strncpy(db->records[db->count].name, name, NAME_LENGTH - 1);
        strncpy(db->records[db->count].email, email, EMAIL_LENGTH - 1);
        db->count++;
    } else {
        printf("Database is full!\n");
    }
}

// Function to create an index based on ID
void createIndex(Database *db, Index *index) {
    for (int i = 0; i < db->count; i++) {
        index->index[i].id = db->records[i].id;
        index->index[i].recordIndex = i;
    }
    index->count = db->count;
}

// Function to search for a record in the database using its index
Record* searchRecord(Index *index, Database *db, int id) {
    for (int i = 0; i < index->count; i++) {
        if (index->index[i].id == id) {
            return &db->records[index->index[i].recordIndex];
        }
    }
    return NULL; // Not found
}

// Function to display a record
void displayRecord(Record *record) {
    if (record != NULL) {
        printf("ID: %d\n", record->id);
        printf("Name: %s\n", record->name);
        printf("Email: %s\n", record->email);
    } else {
        printf("Record not found!\n");
    }
}

// Function to display all records in the database
void displayAllRecords(Database *db) {
    for (int i = 0; i < db->count; i++) {
        displayRecord(&db->records[i]);
        printf("\n");
    }
}

int main() {
    Database db;
    Index index;

    initDatabase(&db);
    
    // Adding sample records to the database
    addRecord(&db, 1, "Alice Johnson", "alice@example.com");
    addRecord(&db, 2, "Bob Smith", "bob@example.com");
    addRecord(&db, 3, "Charlie Brown", "charlie@example.com");

    // Display all records
    printf("All Records:\n");
    displayAllRecords(&db);

    // Create an index for the records
    createIndex(&db, &index);

    // Searching for a specific record
    int searchId = 2; // For example, we want to search for Bob Smith
    Record *result = searchRecord(&index, &db, searchId);
    
    printf("Searching for record with ID %d:\n", searchId);
    displayRecord(result);

    // Adding another record
    printf("\nAdding a new record:\n");
    addRecord(&db, 4, "Diana Prince", "diana@example.com");
    
    // Display updated records
    printf("Updated All Records:\n");
    displayAllRecords(&db);
    
    return 0;
}