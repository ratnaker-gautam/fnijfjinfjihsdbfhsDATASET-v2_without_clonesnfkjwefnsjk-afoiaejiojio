//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define ID_LENGTH 10
#define NAME_LENGTH 50
#define ADDRESS_LENGTH 100

typedef struct {
    char studentID[ID_LENGTH];
    char name[NAME_LENGTH];
    char address[ADDRESS_LENGTH];
} StudentRecord;

typedef struct {
    StudentRecord records[MAX_RECORDS];
    int count;
} Database;

typedef struct {
    char studentID[ID_LENGTH];
    int recordIndex; // Index of the record in the main database
} IndexEntry;

typedef struct {
    IndexEntry index[MAX_RECORDS];
    int count;
} Index;

// Function declarations
void initializeDatabase(Database *db);
void addRecord(Database *db, const char *id, const char *name, const char *address, Index *index);
int searchRecord(Database *db, Index *index, const char *id);
void printRecord(const StudentRecord *record);
void displayAllRecords(const Database *db);
void initializeIndex(Index *index);

// Entry point
int main() {
    Database db;
    Index index;

    initializeDatabase(&db);
    initializeIndex(&index);

    // Adding records
    addRecord(&db, "S001", "Alice Johnson", "123 Elm Street", &index);
    addRecord(&db, "S002", "Bob Smith", "456 Oak Avenue", &index);
    addRecord(&db, "S003", "Charlie Brown", "789 Pine Lane", &index);

    // Display all records
    printf("All student records:\n");
    displayAllRecords(&db);

    // Searching for a record
    char idToSearch[ID_LENGTH];
    printf("\nEnter student ID to search: ");
    scanf("%s", idToSearch);
    
    int foundIndex = searchRecord(&db, &index, idToSearch);
    if (foundIndex >= 0) {
        printf("Record found:\n");
        printRecord(&db.records[foundIndex]);
    } else {
        printf("Record not found for ID: %s\n", idToSearch);
    }

    return 0;
}

void initializeDatabase(Database *db) {
    db->count = 0; // Start with no records
}

void initializeIndex(Index *index) {
    index->count = 0; // Start with no index entries
}

void addRecord(Database *db, const char *id, const char *name, const char *address, Index *index) {
    if (db->count < MAX_RECORDS) {
        strcpy(db->records[db->count].studentID, id);
        strcpy(db->records[db->count].name, name);
        strcpy(db->records[db->count].address, address);

        // Add to index
        strcpy(index->index[index->count].studentID, id);
        index->index[index->count].recordIndex = db->count;
        index->count++;

        db->count++;
        printf("Record for %s added successfully.\n", name);
    } else {
        printf("Database is full! Cannot add more records.\n");
    }
}

int searchRecord(Database *db, Index *index, const char *id) {
    for (int i = 0; i < index->count; i++) {
        if (strcmp(index->index[i].studentID, id) == 0) {
            return index->index[i].recordIndex; // Return the index of the main database record
        }
    }
    return -1; // Not found
}

void printRecord(const StudentRecord *record) {
    printf("Student ID: %s\n", record->studentID);
    printf("Name: %s\n", record->name);
    printf("Address: %s\n", record->address);
}

void displayAllRecords(const Database *db) {
    for (int i = 0; i < db->count; i++) {
        printRecord(&db->records[i]);
        printf("---------------\n");
    }
}