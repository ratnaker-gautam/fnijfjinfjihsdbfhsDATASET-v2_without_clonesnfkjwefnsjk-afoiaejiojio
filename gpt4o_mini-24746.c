//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define RECORD_SIZE 50

typedef struct {
    char name[RECORD_SIZE];
    int age;
    char address[RECORD_SIZE];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Database;

typedef struct {
    char name[RECORD_SIZE];
    int recordIndex;
} Index;

typedef struct {
    Index indices[MAX_RECORDS];
    int count;
} IndexDatabase;

void initializeDatabase(Database *db) {
    db->count = 0;    
}

void initializeIndexDatabase(IndexDatabase *idb) {
    idb->count = 0;    
}

void addRecord(Database *db, const char *name, int age, const char *address) {
    if (db->count < MAX_RECORDS) {
        strncpy(db->records[db->count].name, name, RECORD_SIZE);
        db->records[db->count].age = age;
        strncpy(db->records[db->count].address, address, RECORD_SIZE);
        db->count++;
    } else {
        printf("Database is full!\n");
    }
}

void createIndex(Database *db, IndexDatabase *idb) {
    for (int i = 0; i < db->count; i++) {
        strncpy(idb->indices[i].name, db->records[i].name, RECORD_SIZE);
        idb->indices[i].recordIndex = i;
    }
    idb->count = db->count;
}

int compareIndices(const void *a, const void *b) {
    return strcmp(((Index *)a)->name, ((Index *)b)->name);
}

void sortIndex(IndexDatabase *idb) {
    qsort(idb->indices, idb->count, sizeof(Index), compareIndices);
}

int searchIndex(IndexDatabase *idb, const char *key) {
    for (int i = 0; i < idb->count; i++) {
        if (strcmp(idb->indices[i].name, key) == 0) {
            return idb->indices[i].recordIndex;
        }
    }
    return -1;
}

void displayRecord(Database *db, int index) {
    if (index >= 0 && index < db->count) {
        printf("Record %d:\n", index);
        printf("Name: %s\n", db->records[index].name);
        printf("Age: %d\n", db->records[index].age);
        printf("Address: %s\n", db->records[index].address);
    } else {
        printf("Invalid record index!\n");
    }
}

void displayAllRecords(Database *db) {
    for (int i = 0; i < db->count; i++) {
        displayRecord(db, i);
        printf("\n");
    }
}

int main() {
    Database db;
    IndexDatabase idb;

    initializeDatabase(&db);
    initializeIndexDatabase(&idb);

    addRecord(&db, "Alice Smith", 30, "123 Maple Street");
    addRecord(&db, "Bob Johnson", 25, "456 Oak Avenue");
    addRecord(&db, "Charlie Brown", 22, "789 Pine Road");
    addRecord(&db, "Diana Prince", 35, "321 Birch Boulevard");

    printf("All Records:\n");
    displayAllRecords(&db);

    createIndex(&db, &idb);
    sortIndex(&idb);

    char query[RECORD_SIZE];
    printf("Enter name to search: ");
    fgets(query, RECORD_SIZE, stdin);
    query[strcspn(query, "\n")] = 0; // Remove newline character

    int recordIndex = searchIndex(&idb, query);
    if (recordIndex != -1) {
        printf("Record found:\n");
        displayRecord(&db, recordIndex);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}