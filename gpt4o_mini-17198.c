//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define NAME_LEN 50

typedef struct {
    int id;
    char name[NAME_LEN];
} Record;

typedef struct {
    Record records[MAX];
    int size;
} Database;

// Function Declarations
void initializeDatabase(Database *db);
void addRecord(Database *db, int id, const char *name);
void displayRecords(Database *db);
void indexRecords(Database *db);
int compare(const void *a, const void *b);
void searchRecord(Database *db, int id);

int main() {
    Database db;
    initializeDatabase(&db);

    // Adding records to the database
    addRecord(&db, 3, "Alice");
    addRecord(&db, 1, "Bob");
    addRecord(&db, 5, "Charlie");
    addRecord(&db, 2, "David");
    addRecord(&db, 4, "Eve");

    printf("All Records:\n");
    displayRecords(&db);

    // Indexing records for faster searches
    indexRecords(&db);
    
    // Searching for a specific record
    printf("Searching for record with ID 3:\n");
    searchRecord(&db, 3);
    
    printf("Searching for record with ID 10 (not exist):\n");
    searchRecord(&db, 10);

    return 0;
}

// Function to initialize the database
void initializeDatabase(Database *db) {
    db->size = 0;
}

// Function to add a record to the database
void addRecord(Database *db, int id, const char *name) {
    if (db->size < MAX) {
        db->records[db->size].id = id;
        strncpy(db->records[db->size].name, name, NAME_LEN - 1);
        db->records[db->size].name[NAME_LEN - 1] = '\0'; // Ensure null-termination
        db->size++;
        printf("Record added: ID = %d, Name = %s\n", id, name);
    } else {
        printf("Database is full! Cannot add more records.\n");
    }
}

// Function to display all records
void displayRecords(Database *db) {
    for (int i = 0; i < db->size; i++) {
        printf("ID: %d, Name: %s\n", db->records[i].id, db->records[i].name);
    }
}

// Function to index records based on ID
void indexRecords(Database *db) {
    qsort(db->records, db->size, sizeof(Record), compare);
    printf("Records have been indexed based on ID!\n");
}

// Comparison function for qsort
int compare(const void *a, const void *b) {
    Record *recordA = (Record *)a;
    Record *recordB = (Record *)b;
    return (recordA->id - recordB->id);
}

// Function to search for a record by ID
void searchRecord(Database *db, int id) {
    Record key = {id, ""};
    Record *result = (Record *)bsearch(&key, db->records, db->size, sizeof(Record), compare);

    if (result) {
        printf("Record found: ID = %d, Name = %s\n", result->id, result->name);
    } else {
        printf("Record with ID %d not found!\n", id);
    }
}