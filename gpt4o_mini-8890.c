//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50
#define INDEX_LENGTH 100

typedef struct {
    int id;
    char name[NAME_LENGTH];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Database;

typedef struct {
    int index[MAX_RECORDS];
    int count;
} Index;

void initializeDatabase(Database *db) {
    db->count = 0;
}

void addRecord(Database *db, int id, const char *name) {
    if (db->count < MAX_RECORDS) {
        db->records[db->count].id = id;
        strncpy(db->records[db->count].name, name, NAME_LENGTH);
        db->count++;
    } else {
        printf("Database is full, cannot add more records.\n");
    }
}

void displayRecords(Database *db) {
    printf("\nCurrent Records:\n");
    for (int i = 0; i < db->count; i++) {
        printf("ID: %d, Name: %s\n", db->records[i].id, db->records[i].name);
    }
}

void generateIndex(Database *db, Index *index) {
    index->count = db->count;
    for (int i = 0; i < db->count; i++) {
        index->index[i] = db->records[i].id;
    }
}

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void sortIndex(Index *index) {
    qsort(index->index, index->count, sizeof(int), compare);
}

int binarySearchIndex(Index *index, int id) {
    int left = 0;
    int right = index->count - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (index->index[mid] == id) {
            return mid; // Element found
        } else if (index->index[mid] < id) {
            left = mid + 1; // Search in the right half
        } else {
            right = mid - 1; // Search in the left half
        }
    }
    
    return -1; // Element not found
}

void findRecordById(Database *db, Index *index, int id) {
    int foundIndex = binarySearchIndex(index, id);
    if (foundIndex != -1) {
        printf("\nRecord Found: ID = %d, Name = %s\n", id, db->records[foundIndex].name);
    } else {
        printf("\nRecord with ID %d not found.\n", id);
    }
}

int main() {
    Database db;
    Index index;

    initializeDatabase(&db);

    addRecord(&db, 1, "Alice");
    addRecord(&db, 2, "Bob");
    addRecord(&db, 3, "Charlie");
    addRecord(&db, 4, "David");
    
    displayRecords(&db);

    generateIndex(&db, &index);
    sortIndex(&index);

    int idToFind;
    printf("Enter ID to find: ");
    scanf("%d", &idToFind);

    findRecordById(&db, &index, idToFind);

    return 0;
}