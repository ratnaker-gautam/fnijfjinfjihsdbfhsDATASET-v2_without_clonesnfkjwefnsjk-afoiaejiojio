//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_LENGTH 256

typedef struct {
    int id;
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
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

Database db;
Index dbIndex;

// Function to initialize the database and index
void initDatabase() {
    db.count = 0;
    dbIndex.count = 0;
}

// Function to add a record to the database
void addRecord(int id, const char *name, const char *email) {
    if (db.count < MAX_RECORDS) {
        Record newRecord;
        newRecord.id = id;
        strncpy(newRecord.name, name, MAX_LENGTH);
        strncpy(newRecord.email, email, MAX_LENGTH);
        db.records[db.count++] = newRecord;

        // Update index
        dbIndex.entries[dbIndex.count].id = id;
        dbIndex.entries[dbIndex.count].recordIndex = db.count - 1;
        dbIndex.count++;
    } else {
        printf("Database is full. Cannot add more records.\n");
    }
}

// Function to find a record by ID using the index
Record* findRecordById(int id) {
    for (int i = 0; i < dbIndex.count; i++) {
        if (dbIndex.entries[i].id == id) {
            return &db.records[dbIndex.entries[i].recordIndex];
        }
    }
    return NULL;
}

// Function to display a record
void displayRecord(const Record *record) {
    if (record != NULL) {
        printf("ID: %d\n", record->id);
        printf("Name: %s\n", record->name);
        printf("Email: %s\n", record->email);
    } else {
        printf("Record not found.\n");
    }
}

// Function to display all records
void displayAllRecords() {
    for (int i = 0; i < db.count; i++) {
        displayRecord(&db.records[i]);
        printf("-------------------\n");
    }
}

// Function to delete a record by ID
void deleteRecordById(int id) {
    Record* record = findRecordById(id);
    if (record != NULL) {
        int index = record - db.records;
        // Shift records left to fill the gap
        for (int i = index; i < db.count - 1; i++) {
            db.records[i] = db.records[i + 1];
        }
        db.count--;
        
        // Update index
        for (int i = 0; i < dbIndex.count; i++) {
            if (dbIndex.entries[i].id == id) {
                // Shift index entries left to fill the gap
                for (int j = i; j < dbIndex.count - 1; j++) {
                    dbIndex.entries[j] = dbIndex.entries[j + 1];
                }
                dbIndex.count--;
                break;
            }
        }
    } else {
        printf("Record not found. Cannot delete.\n");
    }
}

int main() {
    initDatabase();
    
    // Adding some test records
    addRecord(1, "Alice Smith", "alice@example.com");
    addRecord(2, "Bob Johnson", "bob@example.com");
    addRecord(3, "Charlie Brown", "charlie@example.com");

    printf("All Records:\n");
    displayAllRecords();

    printf("Finding record with ID 2:\n");
    Record* record = findRecordById(2);
    displayRecord(record);

    printf("Deleting record with ID 1:\n");
    deleteRecordById(1);
    
    printf("All Records After Deletion:\n");
    displayAllRecords();

    return 0;
}