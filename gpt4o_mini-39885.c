//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: irregular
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

Database db; 

void initializeDatabase() {
    db.count = 0; 
}

void addRecord(int id, const char *name) {
    if (db.count < MAX_RECORDS) {
        db.records[db.count].id = id; 
        strncpy(db.records[db.count].name, name, MAX_NAME_LENGTH-1);
        db.records[db.count].name[MAX_NAME_LENGTH-1] = '\0'; 
        db.count++; 
    } else {
        printf("Database is full, unable to add record.\n");
    }
}

int compareById(const void *a, const void *b) {
    return ((Record *)a)->id - ((Record *)b)->id; 
}

int compareByName(const void *a, const void *b) {
    return strcmp(((Record *)a)->name, ((Record *)b)->name); 
}

void sortRecords(int (*compareFunc)(const void *, const void *)) {
    qsort(db.records, db.count, sizeof(Record), compareFunc); 
}

void printRecords() {
    for (int i = 0; i < db.count; i++) {
        printf("ID: %d, Name: %s\n", db.records[i].id, db.records[i].name); 
    }
}

void searchRecord(int id) {
    for (int i = 0; i < db.count; i++) {
        if (db.records[i].id == id) {
            printf("Record found: ID: %d, Name: %s\n", db.records[i].id, db.records[i].name); 
            return; 
        }
    }
    printf("Record with ID %d not found.\n", id);
}

void searchByName(const char *name) {
    for (int i = 0; i < db.count; i++) {
        if (strcmp(db.records[i].name, name) == 0) {
            printf("Record found: ID: %d, Name: %s\n", db.records[i].id, db.records[i].name); 
            return; 
        }
    }
    printf("Record with Name %s not found.\n", name);
}

int main() {
    initializeDatabase(); 
    addRecord(1, "Alice"); 
    addRecord(2, "Bob"); 
    addRecord(3, "Charlie"); 

    printf("Original Records:\n");
    printRecords(); 

    printf("\nSorted by ID:\n");
    sortRecords(compareById); 
    printRecords(); 

    printf("\nSorted by Name:\n");
    sortRecords(compareByName); 
    printRecords(); 

    printf("\nSearching for ID 2:\n");
    searchRecord(2); 

    printf("\nSearching for Name 'Charlie':\n");
    searchByName("Charlie"); 

    printf("\nTrying to search for a non-existent record by ID:\n");
    searchRecord(10); 

    return 0; 
}