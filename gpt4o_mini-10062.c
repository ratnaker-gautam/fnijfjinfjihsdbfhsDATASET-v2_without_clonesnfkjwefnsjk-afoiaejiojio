//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
    float value;
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Database;

Database db;

void initializeDatabase() {
    db.count = 0;
}

void addRecord(int id, const char *name, float value) {
    if (db.count < MAX_RECORDS) {
        Record newRecord;
        newRecord.id = id;
        strncpy(newRecord.name, name, NAME_LENGTH - 1);
        newRecord.name[NAME_LENGTH - 1] = '\0'; // Ensure null-termination
        newRecord.value = value;

        db.records[db.count] = newRecord;
        db.count++;
        printf("Added record: [%d] %s with value %.2f\n", id, name, value);
    } else {
        printf("Database is full! Cannot add more records.\n");
    }
}

Record* searchByName(const char *name) {
    for (int i = 0; i < db.count; i++) {
        if (strcmp(db.records[i].name, name) == 0) {
            return &db.records[i];
        }
    }
    return NULL;
}

void displayRecord(const Record *record) {
    if (record) {
        printf("Record found: [%d] %s with value %.2f\n", record->id, record->name, record->value);
    } else {
        printf("No record found.\n");
    }
}

void displayAllRecords() {
    printf("All records in the database:\n");
    for (int i = 0; i < db.count; i++) {
        printf("[%d] %s with value %.2f\n", db.records[i].id, db.records[i].name, db.records[i].value);
    }
}

int main() {
    initializeDatabase();
    
    // Adding records into the database
    addRecord(1, "Alice", 120.50);
    addRecord(2, "Bob", 250.75);
    addRecord(3, "Charlie", 99.99);
    addRecord(4, "Diana", 150.20);
    addRecord(5, "Eve", 300.00);

    printf("Searching for record named 'Charlie'...\n");
    Record *foundRecord = searchByName("Charlie");
    displayRecord(foundRecord);

    printf("Searching for record named 'Alice'...\n");
    foundRecord = searchByName("Alice");
    displayRecord(foundRecord);

    printf("Searching for unknown record 'Zara'...\n");
    foundRecord = searchByName("Zara");
    displayRecord(foundRecord);

    // Display all records
    displayAllRecords();

    return 0;
}